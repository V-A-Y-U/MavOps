// Starts the app: loads the font, registers the map view, opens the dashboard and attaches the offline map.
#include <QDebug>
#include <QFont>
#include <QFontDatabase>
#include <QGuiApplication>
#include <QQmlApplicationEngine>

#include "ArcGISRuntimeEnvironment.h"
#include "LicenseResult.h"
#include "MapQuickView.h"
#include "panels/map/offline_map.hpp"

using namespace Esri::ArcGISRuntime;

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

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

    QQmlApplicationEngine engine;
    engine.loadFromModule("frontend", "Dashboard");
    if (engine.rootObjects().isEmpty()) return -1;

    if (!attachOfflineMap(engine.rootObjects().first(), MAPS_DIR))
        qWarning() << "Map view not found: the map panel will stay empty.";

    return app.exec();
}
