#include <cstdio>
#include <string>

#include <QCoreApplication>
#include <QMetaObject>

#include "ThingBootSDK.h"

int main(int argc, char** argv) {
    QCoreApplication app(argc, argv);
    ThingBootDevice device;
    device.onDebug([](const std::string& category, const std::string& message) {
        std::printf("[%s] %s\n", category.c_str(), message.c_str());
    });
    device.setApplicationID(1);
    device.setStorageDir("thingboot-data");
    device.setProduct("YOUR_PRODUCT_KEY", "YOUR_PRODUCT_SECRET",
        "qt-host-demo", "host", "0.1.0");
    device.setActiveCode("YOUR_ACTIVE_CODE");
    device.Order.onOrder([&app, &device](const std::string& mid, const std::string& data) {
        QMetaObject::invokeMethod(&app, [&device, mid, data] {
            std::printf("order mid=%s data=%s\n", mid.c_str(), data.c_str());
            device.Order.replyMessage(mid, "{\"result\":0}");
        }, Qt::QueuedConnection);
    });
    device.State.onFetch([] { return std::string("{\"relay1\":1}"); });
    if (device.setup() != ERR_OK) {
        std::fprintf(stderr, "setup failed\n");
        return 1;
    }

    QObject::connect(&app, &QCoreApplication::aboutToQuit, [&device] { device.close(); });
    return app.exec();
}
