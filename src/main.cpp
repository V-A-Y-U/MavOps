#include <QDebug>
#include <QFont>
#include <QFontDatabase>
#include <QGuiApplication>
#include <QQmlApplicationEngine>

#include "ArcGISRuntimeEnvironment.h"
#include "LicenseResult.h"
#include "MapQuickView.h"
#include <MavOps/map/map_view.hpp>
#include <MavOps/fleet/fleet.hpp>
#include <MavOps/hud/telem.hpp>
#include <MavOps/params/params.hpp>
#include <MavOps/flog/flog.hpp>
#include <MavOps/map/fence/parser.hpp>
#include <MavOps/map/fence/fence.hpp>
#include <MavOps/control/weather.hpp>

#include <iostream>
#include <mavsdk.hpp>

#define FENCE_PATH "assets/fence/jadavpur.kml"

using namespace Esri::ArcGISRuntime;
using namespace mavsdk;

int main(int argc, char *argv[])
{
    Q_UNUSED(argc);
    Q_UNUSED(argv);

    initMavsdkLogging();
    // qputenv("QT_FFMPEG_DECODING_HW_DEVICE_TYPES", "");

    QGuiApplication app(argc, argv);

    const QString licenseString = "nativelite,3000,rudbcb4p500w,none,XXM9LNBHXPL7RJE15016";
    LicenseResult result = ArcGISRuntimeEnvironment::setLicense(licenseString);

    int fontId = QFontDatabase::addApplicationFont( ":/qt/qml/frontend/assets/fonts/OpenSans-SemiBold.ttf");
    if (fontId != -1) {
        QFont font(QFontDatabase::applicationFontFamilies(fontId).at(0));

        font.setWeight(QFont::DemiBold);
        font.setPixelSize(11);
        app.setFont(font);
    }

    qmlRegisterType<Esri::ArcGISRuntime::MapQuickView>("Esri.Mapping", 1, 0, "MapView");

    QQmlApplicationEngine engine;
    engine.loadFromModule("frontend", "Dashboard");
    if (engine.rootObjects().isEmpty()) return -1;

    std::vector<Waypt> kml_waypoints = parse_kml(FENCE_PATH, Shapes::Polygon);
    if (kml_waypoints.empty()) kml_waypoints = parse_kml(FENCE_PATH, Shapes::LineString);
    std::cout << "Loaded " << kml_waypoints.size() << " waypoints from " << FENCE_PATH << "\n";

    if (!attachOfflineMap(engine.rootObjects().first(), MAPS_DIR))
        qWarning() << "Map view not found: the map panel will stay empty.";

    if (!drawGeofence(engine.rootObjects().first(), kml_waypoints))
        qWarning() << "Map view not found: the geofence will not be drawn.";

    if (!init_weather_service(engine.rootObjects().first(), kml_waypoints))
        qWarning() << "Weather service failed to initialize.";

    if (!init_fleet_manager(engine.rootObjects().first()))
        qWarning() << "Fleet manager failed to initialize.";

    int ret = app.exec();

    stop_fleet_manager();
    return ret;
}
