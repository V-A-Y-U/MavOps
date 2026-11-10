#include <QDebug>
#include <QFont>
#include <QFontDatabase>
#include <QGuiApplication>
#include <QQmlApplicationEngine>

#include "ArcGISRuntimeEnvironment.h"
#include "LicenseResult.h"
#include "MapQuickView.h"
#include <MavOps/map/map_view.hpp>
#include <MavOps/hud/telem.hpp>
#include <MavOps/params/params.hpp>

#include <iostream>
#include <mavsdk.hpp>

#define CONNECTION_URL "udpin://0.0.0.0:14540"

using namespace Esri::ArcGISRuntime;
using namespace mavsdk;

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    const char *connection_url = (argc > 1) ? argv[1] : CONNECTION_URL;

    const QString licenseString = "nativelite,3000,rudbcb4p500w,none,XXM9LNBHXPL7RJE15016";
    LicenseResult result = ArcGISRuntimeEnvironment::setLicense(licenseString);

    int fontId = QFontDatabase::addApplicationFont( ":/qt/qml/frontend/assets/fonts/OpenSans-SemiBold.ttf");
    if (fontId != -1) {
        QFont font(QFontDatabase::applicationFontFamilies(fontId).at(0));

        font.setWeight(QFont::DemiBold);
        font.setPixelSize(14);
        app.setFont(font);
    }

    qmlRegisterType<Esri::ArcGISRuntime::MapQuickView>("Esri.Mapping", 1, 0, "MapView");

    Mavsdk mavsdk{Mavsdk::Configuration{ComponentType::GroundStation}};
    ConnectionResult conn_result = mavsdk.add_any_connection(connection_url);
    if (conn_result != ConnectionResult::Success) {
        std::cerr << "Failed to connect to " << connection_url << ": "
                  << conn_result << "\n";
        return 1;
    }

    std::cout << "Waiting for autopilot connection...\n";
    auto opt_system = mavsdk.first_autopilot(5.0);
    if (!opt_system) {
        std::cerr << "Timed out waiting for autopilot.\n";
        return 1;
    }
    std::shared_ptr<System> system = opt_system.value();
    std::cout << "Connected to autopilot system.\n";

    QQmlApplicationEngine engine;
    engine.loadFromModule("frontend", "Dashboard");
    if (engine.rootObjects().isEmpty()) return -1;

    if (!attachOfflineMap(engine.rootObjects().first(), MAPS_DIR))
        qWarning() << "Map view not found: the map panel will stay empty.";

    if (!attachHudTelemetry(engine.rootObjects().first(), system))
        qWarning() << "HUD view not found: telemetry will not update the HUD.";

    if (!attachSubDisplayParams(engine.rootObjects().first(), system))
        qWarning() << "SubDisplay param view not found: parameters will not update.";

    int ret = app.exec();

    // Clean up telemetry and param plugins and release system reference before Mavsdk is destroyed
    detachSubDisplayParams();
    detachHudTelemetry();
    system.reset();

    return ret;
}
