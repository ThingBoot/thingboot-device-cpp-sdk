// ThingBoot Device SDK (C++ Host) - 网络子模块
#ifndef THINGBOOT_SDK_NETWORK_H
#define THINGBOOT_SDK_NETWORK_H

#include <cstddef>
#include <cstdint>
#include <string>

#include "Errors.h"

class ThingBootDeviceImpl;

using ThingBootWiFiConfigRequestCallback = int32_t (*)(uintptr_t user,
    const char* method, const char* action, const char* params, const char* data,
    char* output, size_t outputSize);
using ThingBootWiFiConfigResponseCallback = void (*)(uintptr_t user);

struct ThingBootWiFiDriver {
    uintptr_t context = 0;
    int32_t (*verify)(uintptr_t context, const char* ssid, const char* psk,
        char* ip, size_t ipSize) = nullptr;
    int32_t (*configStart)(uintptr_t context, const char* name,
        ThingBootWiFiConfigRequestCallback request,
        ThingBootWiFiConfigResponseCallback responded, uintptr_t callbackUser) = nullptr;
    int32_t (*configStop)(uintptr_t context) = nullptr;
};

class ThingBootNetwork {
public:
    explicit ThingBootNetwork(ThingBootDeviceImpl* impl = nullptr) : _impl(impl) {}

    std::string getNetworkInfo();
    int32_t installWiFiVerification(const ThingBootWiFiDriver& driver);
    int32_t installWiFiConfig(const ThingBootWiFiDriver& driver);

    int connectWiFi(const std::string&, const std::string&) { return ERR_UNSUPPORTED; }
    int disconnectWiFi() { return ERR_UNSUPPORTED; }
    int clearWiFiConfig() { return ERR_UNSUPPORTED; }
    int connectEthernet() { return ERR_UNSUPPORTED; }
    int disconnectEthernet() { return ERR_UNSUPPORTED; }
    int connectGSM() { return ERR_UNSUPPORTED; }
    int disconnectGSM() { return ERR_UNSUPPORTED; }
    int installEthernet() { return ERR_UNSUPPORTED; }
    int installGSM() { return ERR_UNSUPPORTED; }

private:
    ThingBootDeviceImpl* _impl;
};

#endif // THINGBOOT_SDK_NETWORK_H
