// ThingBoot Device SDK (C++ Host) - 消息通信子模块
#ifndef THINGBOOT_SDK_MESSAGE_H
#define THINGBOOT_SDK_MESSAGE_H

#include <cstdint>
#include <string>

#include "Types.h"

class ThingBootDeviceImpl;

class ThingBootMessage {
public:
    explicit ThingBootMessage(ThingBootDeviceImpl* impl = nullptr) : _impl(impl) {}

    std::string newMid();
    uint16_t publishMessage(const std::string& data, uint32_t device = 0);
    uint16_t publishTo(SysTopic topic, const std::string& mid, const std::string& data,
        uint32_t device = 0);

private:
    ThingBootDeviceImpl* _impl;
};

#endif // THINGBOOT_SDK_MESSAGE_H
