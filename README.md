# ThingBoot Device SDK for C++ Host

芯步设备的 C++ 主机 SDK，面向 Qt 桌面/嵌入式 Linux、软网关、上位机和主机应用。公开 API 保留 `ThingBootDevice` 成员对象形式，业务统一由共享 Native Core 提供。当前锁定 **Native Core 0.13.1 / C ABI 11**；C++ SDK 版本独立。

默认预编译包包含 Windows x64/MSVC，MinGW 使用独立预编译包。Linux、macOS、嵌入式 ARM 和其他工具链需分别构建验证，不混用不同 OS、CPU、ABI 或工具链生成的库。

- 闭源预编译分发：公开 C++ 头 + 单一静态库 + 示例 + 文档，不包含核心源码或内部 C ABI 头。
- C++17、CMake ≥ 3.20；核心所需的 Zephyr/Mbed TLS 对象已合并进静态库，无需另装 asio、Boost 或 Paho。
- 支持平台注册、MQTT、NTP、Config/Event/State/Timer/Message/Api、Gateway、私有化 broker/gateway 和 JSON 元数据 OTA。
- 提供设备级 Zephyr Mesh、BLE GATT 配网和无 BLE 时的 AP + HTTP 配网接口；系统蓝牙、WiFi/AP 与 HTTP 服务由宿主驱动实现。
- ESP 硬件管理、Azure/TLS 不属于当前能力，不以成功桩伪造支持。

## 快速开始

```cpp
#include "ThingBootSDK.h"

ThingBootDevice device;
device.onDebug([](const std::string& category, const std::string& message) {
    printf("[%s] %s\n", category.c_str(), message.c_str());
});
device.setApplicationID(1);
device.setStorageDir("thingboot-data");
device.setProduct("PRODUCT_KEY", "PRODUCT_SECRET", "my-board", "host", "0.1.0");
device.setActiveCode("ACTIVE_CODE");
device.Order.onOrder([&](const std::string& mid, const std::string& data) {
    device.Order.replyMessage(mid, "{\"result\":0}");
});
device.State.onFetch([] { return std::string("{\"relay1\":1}"); });
device.setup();
// 主线程继续工作；无需 loop()。
device.close();
```

## Qt 使用方

SDK 核心不依赖 Qt。`examples/QtGetStarted/` 演示在 `QCoreApplication` 中运行设备，并通过 queued connection 把 SDK 工作线程的命令回调切回 Qt 主线程；GUI 应用也应使用同样的线程边界，不在 SDK 回调中直接操作控件。

```bash
cmake -S examples/QtGetStarted -B build/qt-get-started \
  -DCMAKE_PREFIX_PATH="C:/Qt/6.8.3/msvc2022_64" -DCMAKE_BUILD_TYPE=Release
cmake --build build/qt-get-started --config Release --parallel 2
```

示例支持 Qt5/Qt6 Core，但不同 Qt Kit 必须匹配编译器、CPU 和运行库。已验证 Qt 6.8.3 + MSVC2022 x64 的源码与 dist 使用方；Qt MinGW 需匹配 Kit 自带的 MinGW，Linux GCC、嵌入式 ARM 和 macOS 分别在对应环境验证。`test/qt_consumer.cpp` 是独立 Qt 事件循环与跨线程回调测试，找到 Qt5/Qt6 时自动加入 CTest。

## 构建与消费

```bash
python build.py
python build.py --mingw
```

MSVC 使用 `build/` 和 `dist/`；WinLibs MinGW 使用独立的 `build-mingw/`、`dist-mingw/` 与 `lib/windows-amd64-mingw/`。两种工具链产物不得混用，Windows 消费方需链接 `ws2_32`、`advapi32`、`bcrypt`。

`native-core.json` 锁定核心版本、C ABI 和提交。构建脚本从相邻的 `../thingboot-device-native-core` Git 仓库导出该提交到 `build/pinned-core`；也可用 `THINGBOOT_NATIVE_CORE` 指定同一仓库的其他工作区。校验和编译均针对锁定快照，不使用核心工作区中未锁定的改动。

`python release.py --skip-build` 将 C++ 薄封装、核心及其 Mbed TLS 依赖合并为一个静态库并组装 dist 和可复现的 `dist.zip`；`python release.py --mingw --skip-build` 独立组装 MinGW 包。两者都不执行发布。消费方把 `include/` 加入头文件路径，链接 `lib/<os>-<arch>/thingboot_device.lib` 或 `libthingboot_device.a`，dist 示例的 CMake 已处理 Windows 系统库和 MinGW 静态运行时。

发布分为两个阶段：`python release.py --internal` 只向公司 Gitea 推送内部验证 main、不可覆盖的内部标签和 `internal.json`；内部产物验证后，`python release.py --push --approved <YYYYMMDD.NNN>` 核对其标签与 ZIP SHA-256，再向 GitHub 推送公开 main 和版本标签。公开版本不能与既有版本的不同产物复用。

## 平台与接口差异

- 无公开 `loop()`；`setup()` 启动核心后台任务，`close()` 停止并释放。
- JSON 载荷使用 `std::string`，不移植 MCU 的 JSONVar 层。
- 持久化使用 `storageDir/storage.json`、`storageDir/gwchild.json` 及核心 Mesh 设置文件。
- 普通网络由 OS 管理，WiFi/以太网/GSM 管理方法返回 `ERR_UNSUPPORTED`。`Network.installWiFiVerification` 注入逐槽本地关联与有效 IP 验证；`Network.installWiFiConfig` 注入 AP + HTTP 1982 宿主。AP 与 BLE 配网互斥，HTTP 响应写完后调用 `responded`，核心才触发 `onRestart`。
- `Mesh.install(driver[, credentials])` 安装系统 BLE 驱动，可选同时提供三个 16 字节密钥和单播地址；随后由 `setup()` 和核心后台任务驱动，`close()` 停止。没有独立 Start/Close/adapterID。当前进程同时只允许一个 Mesh Runtime，关闭后可用独立 `storageDir` 重建。`nearby` 通过输出向量返回邻居，扫描、relay、SAR/ACK 和设置持久化由核心负责。
- 普通 `restart()` 返回 `ERR_UNSUPPORTED`。系统 `restart` 命令先应答再调用 `onRestart`，由宿主执行进程重启。OTA 仅请求并校验 JSON 元数据，`onOTA` 以单个 `std::string` 原样接收合法 JSON；文件下载、安装、换入和重启由应用自行处理。保留的 `tb_device_set_ota_self_update` C ABI 明确返回 `ERR_UNSUPPORTED(90001)`。
- `setCredentials` 支持量产/许可证预置；`setPrivateConfig` 可在首次 setup 前写入 broker/gateway 配置。
- 新身份激活前必须调用 `setApplicationID(uint32_t)` 设置非零应用 ID，缺少时 `setup` 返回 `ERR_SYSTEM_VALUE_NULL`。核心按“机器稳定特征 + '.' + 应用 ID”组合种子，再执行 Native 或 Flutter Legacy 身份算法；已有 mac 或完整凭证不重新派生。应用 ID 不代替独立 `storageDir`，同机不同应用必须使用不同目录。
- `setDeviceIdentity(seed, source, algorithm)` 在 `setStorageDir` 后、`setup` 前调用；非法来源被拒绝，可靠来源失败后的安全随机回退由核心负责。
- `Gateway.install(maxChildren)` 必配 `uint16_t` 运行时容量，0 返回 `ERR_SYSTEM_VALUE_NULL`。子设备使用必填 `product` 模型；平台 `child_add/remove/update` 和 `child_found` 由核心处理，公开回调为 `onChildAdd/Remove/Update/Online/Offline`，候选发现使用 `reportChildFound`。注册 children 对账不写 `ext_*`，已有扩展字段保留，新恢复记录默认离线。
- `saveConfig/resetConfig/clearConfig` 只写本地存储，不触发 `onConfig`。`reportConfig(name,value)` 自动生成 MID，显式 MID 形式用于关联 `onConfigAck`；核心不代替应用管理 revision、重试或 ACK 幂等。
- Gateway order/config 转发保留 object、array、string、number、boolean、null 的 JSON 类型。`Message.publishMessage/publishTo` 返回 `uint16_t` 错误码，MQTT 最终 Payload 超过 1024 字节或 Topic 超过 128 字节会明确拒绝。
- Api method/url 去空白，method 转大写并校验空主机；OTA 304 返回 `stage="unchanged"`，不产生 failure 副作用。
- Bench ID 全链路使用 `uint32_t`，支持 0 至 4294967295。
- `setMode("safe")` 屏蔽属性事件、State 周期回调和用户 Timer，有限 Timer 不扣次数；退出 SAFE 后恢复。未激活设备设置非零 Master/Gateway ID 返回 `ERR_SYSTEM_DEVICE_NOT_ACTIVATED(10012)`，清零解绑仍允许。

## API 速查

| 模块 | 方法 |
|---|---|
| Core | 版本/系统信息、设备与工作台/主设备/网关/应用 ID、时区/模式、时间、产品/激活码/宿主身份/凭证/存储、系统与调试回调、setup/close |
| Config | `addConfig` `readConfig` `saveConfig` `clearConfig` `resetConfig` `onConfig` `reportConfig` `onConfigAck` |
| Order / Message | `onOrder` `replyMessage`；`newMid` `publishMessage` `publishTo` |
| Event / State | 属性变化、防抖与事件上报；`onFetch` `onState` `reportState` |
| Timer | `every` `everyCount` `remove` `pause` `resume` |
| Network | `getNetworkInfo` `installWiFiVerification` `installWiFiConfig` |
| Mesh | `install` `installed` `nearby` `scan` 及运行期参数查询/设置入口 |
| Api | `request` `onResponse` `pending` |
| Gateway | 子设备增删查、扩展字段、上下线、对账、命令与配置回调、Child 状态回调、`reportChildFound` |
| OTA | `onOTA` `onRestart` `OTA.begin` `OTA.status` |

错误码见 `include/ThingBootSDK/Errors.h`。Windows 的构建和仿真回归不等于真实蓝牙空口验收；真实 IDF 单设备、多节点 relay/改道以及手机 GATT/AP 仍需在对应硬件和手机环境验收。
