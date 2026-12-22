// ThingBoot Device SDK (C++ Host) - 网关 addon 子模块
#ifndef THINGBOOT_SDK_GATEWAY_H
#define THINGBOOT_SDK_GATEWAY_H

#include <cstdint>
#include <string>
#include <vector>

#include "Types.h"

class ThingBootDeviceImpl;

class ThingBootGateway {
public:
    explicit ThingBootGateway(ThingBootDeviceImpl* impl = nullptr) : _impl(impl) {}

    int install(uint16_t maxChildren);
    bool installed();

    int addChild(uint32_t id, uint32_t product, int64_t active = 0);
    bool findChild(uint32_t id, ThingBootChild& child);
    int updateChildActive(uint32_t id);
    int updateChildExt(uint32_t id, const std::string& str1, const std::string& str2,
        uint32_t val1, uint32_t val2);
    std::vector<uint32_t> childList(const std::string& type = "all");
    int removeChild(uint32_t id);
    int countChildren();
    bool isChildOnline(uint32_t id);
    int setOfflineTimeout(int64_t seconds);

    int onChildOrder(ChildOrderCallback callback);
    int onChildConfig(ChildConfigCallback callback);

    bool reportChildFound(const std::string& payload);
    int onChildAdd(ChildAddCallback callback);
    int onChildRemove(ChildRemoveCallback callback);
    int onChildUpdate(ChildUpdateCallback callback);
    int onChildOnline(ChildStatusCallback callback);
    int onChildOffline(ChildStatusCallback callback);

private:
    ThingBootDeviceImpl* _impl;
};

#endif // THINGBOOT_SDK_GATEWAY_H
