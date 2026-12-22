// ThingBoot Device SDK (C++ Host) - 配置管理子模块
#ifndef THINGBOOT_SDK_CONFIG_H
#define THINGBOOT_SDK_CONFIG_H

#include <cstdint>
#include <string>

#include "Types.h"

class ThingBootDeviceImpl;

class ThingBootConfig {
public:
    explicit ThingBootConfig(ThingBootDeviceImpl* impl = nullptr) : _impl(impl) {}

    int addConfig(const std::string& name, bool hide = false,
        const std::string& group = "");
    int addConfig(const std::string& name, const std::string& defaultValue,
        bool hide = false, const std::string& group = "");
    int addConfig(const std::string& name, const char* defaultValue,
        bool hide = false, const std::string& group = "");
    std::string readConfig(const std::string& name,
        const std::string& defaultValue = "");
    int saveConfig(const std::string& name, const std::string& value);
    int clearConfig();
    int resetConfig(const std::string& name);
    int onConfig(ConfigCallback callback);

    bool reportConfig(const std::string& name, const std::string& value);
    bool reportConfig(const std::string& name, const std::string& value,
        const std::string& mid);
    int onConfigAck(ConfigAckCallback callback);

private:
    ThingBootDeviceImpl* _impl;
};

#endif // THINGBOOT_SDK_CONFIG_H
