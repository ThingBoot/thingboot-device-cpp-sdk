#ifndef THINGBOOT_SDK_MESH_H
#define THINGBOOT_SDK_MESH_H

#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>

class ThingBootDeviceImpl;

using ThingBootBleReceiveCallback = void (*)(uintptr_t user, uint8_t addressType,
    const uint8_t address[6], int8_t rssi, uint8_t advType, int32_t legacyPdu,
    const uint8_t* data, size_t length);
using ThingBootBleSentCallback = void (*)(uintptr_t user, uint8_t events);
using ThingBootBleConfigWriteCallback = void (*)(uintptr_t user, uint8_t type,
    const uint8_t* data, size_t length);
using ThingBootBleConfigDisconnectCallback = void (*)(uintptr_t user);

struct ThingBootBleDriver {
    uintptr_t context = 0;
    int32_t (*start)(uintptr_t context, ThingBootBleReceiveCallback receive,
        ThingBootBleSentCallback sent, uintptr_t callbackUser) = nullptr;
    void (*stop)(uintptr_t context) = nullptr;
    int32_t (*advertise)(uintptr_t context, uint32_t options, uint32_t intervalMin,
        uint32_t intervalMax, const uint8_t* data, size_t length,
        uint16_t timeoutMs, uint8_t events) = nullptr;
    int32_t (*stopAdvertising)(uintptr_t context) = nullptr;
    int32_t (*scanStart)(uintptr_t context, uint8_t type, uint16_t interval, uint16_t window) = nullptr;
    int32_t (*scanStop)(uintptr_t context) = nullptr;
    void (*identityAddress)(uintptr_t context, uint8_t* type, uint8_t address[6]) = nullptr;
    int32_t (*configStart)(uintptr_t context, const char* name, const char* info,
        ThingBootBleConfigWriteCallback write, ThingBootBleConfigDisconnectCallback disconnect,
        uintptr_t callbackUser) = nullptr;
    int32_t (*configNotify)(uintptr_t context, const uint8_t* data, size_t length) = nullptr;
    int32_t (*configStop)(uintptr_t context) = nullptr;
};

struct ThingBootMeshCredentials {
    std::array<uint8_t, 16> netKey{};
    std::array<uint8_t, 16> appKey{};
    std::array<uint8_t, 16> devKey{};
    uint16_t address = 0;
};

class ThingBootMesh {
public:
    explicit ThingBootMesh(ThingBootDeviceImpl* impl = nullptr) : _impl(impl) {}

    int32_t install(const ThingBootBleDriver& driver);
    int32_t install(const ThingBootBleDriver& driver, const ThingBootMeshCredentials& credentials);
    bool installed();

    uint32_t getMasterID();
    int32_t nearby(std::vector<uint32_t>& output);
    int32_t scan(uint32_t seconds, int32_t ttl = 1);

    int32_t setAdvertiseInterval(uint16_t minMs, uint16_t maxMs);
    int32_t setFragmentInterval(uint16_t ms);
    int32_t setRetry(uint8_t rounds, uint16_t delayMs);
    int32_t setNearbyTimeout(uint16_t seconds);

private:
    ThingBootDeviceImpl* _impl;
};

#endif
