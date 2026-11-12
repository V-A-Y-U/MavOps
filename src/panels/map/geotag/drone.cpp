// Drone: red arrow at each drone's current position; moves markers when updated.
#include <MavOps/map/geotag/geotag.hpp>
#include <MavOps/map/geotag/internal.hpp>
#include <MavOps/map/util/symbols.hpp>

#include "AttributeListModel.h"
#include "Graphic.h"
#include "GraphicListModel.h"
#include "GraphicsOverlay.h"
#include "MapQuickView.h"
#include "PictureMarkerSymbol.h"
#include "Point.h"
#include "SpatialReference.h"
#include "SymbolTypes.h"
#include "TextSymbol.h"

#include <QVariantMap>

using namespace Esri::ArcGISRuntime;

const QString kDroneNumberAttr = QStringLiteral("droneId");
const QString kDroneLabelAttr = QStringLiteral("droneLabel");

static bool moveFleetDrone(GraphicsOverlay *overlay, int id, const Point &point, double heading)
{
    bool moved = false;
    for (int i = 0; i < overlay->graphics()->size(); ++i) {
        Graphic *graphic = overlay->graphics()->at(i);
        if (graphic->attributes()->attributeValue(kDroneNumberAttr).toInt() == id) {
            graphic->setGeometry(point);
            if (auto *pms = dynamic_cast<PictureMarkerSymbol*>(graphic->symbol())) {
                pms->setAngle(static_cast<float>(heading));
            }
            moved = true;
        } else if (graphic->attributes()->attributeValue(kDroneLabelAttr).toInt() == id) {
            graphic->setGeometry(point);
        }
    }
    return moved;
}

bool drawFleetDrone(QObject *window, int droneId, const QString &name, double latDeg, double lonDeg, double headingDeg, bool isActive)
{
    Q_UNUSED(isActive);
    return runOnMap(window, [droneId, name, latDeg, lonDeg, headingDeg](MapQuickView *view) {
        GraphicsOverlay *overlay = geotagOverlay(view, kDroneOverlay);
        const Point point(lonDeg, latDeg, SpatialReference::wgs84());

        if (moveFleetDrone(overlay, droneId, point, headingDeg))
            return;

        const QVariantMap idAttr{{kDroneNumberAttr, droneId}};
        const QVariantMap labelAttr{{kDroneLabelAttr, droneId}};

        Symbol *sym = droneSymbol(overlay);
        if (auto *pms = dynamic_cast<PictureMarkerSymbol*>(sym)) {
            pms->setAngle(static_cast<float>(headingDeg));
        }

        overlay->graphics()->append(new Graphic(point, idAttr, sym, overlay));

        TextSymbol *label = new TextSymbol(name, Qt::white, 10, HorizontalAlignment::Center, VerticalAlignment::Top, overlay);
        label->setFontWeight(FontWeight::Bold);
        label->setHaloColor(Qt::black);
        label->setHaloWidth(2);
        label->setOffsetY(-16);
        overlay->graphics()->append(new Graphic(point, labelAttr, label, overlay));
    });
}

bool drawDrone(QObject *window, double latDeg, double lonDeg)
{
    return drawFleetDrone(window, 1, QStringLiteral("Drishti"), latDeg, lonDeg, 0.0, true);
}
