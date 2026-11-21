// Drones: one arrow per drone at its position, rotated to its heading; the selected drone is red, the rest white. Each move also records its trail.
#include <MavOps/map/geotag/geotag.hpp>
#include <MavOps/map/geotag/internal.hpp>
#include <MavOps/map/util/symbols.hpp>

#include "AttributeListModel.h"
#include "Graphic.h"
#include "GraphicListModel.h"
#include "GraphicsOverlay.h"
#include "MapQuickView.h"
#include "MarkerSymbol.h"
#include "Point.h"
#include "SpatialReference.h"

#include <QVariantMap>

using namespace Esri::ArcGISRuntime;

const QString kDroneIdAttr = QStringLiteral("droneId");
const QString kDroneActiveAttr = QStringLiteral("isActive");

static int s_selectedDroneId = 0;

static Symbol *arrowSymbol(bool isActive, double headingDeg, QObject *parent)
{
    Symbol *symbol = droneSymbol(isActive, parent);
    if (auto *marker = dynamic_cast<MarkerSymbol *>(symbol))
        marker->setAngle(static_cast<float>(headingDeg));
    return symbol;
}

static Graphic *findDroneArrow(GraphicsOverlay *overlay, int droneId)
{
    for (int i = 0; i < overlay->graphics()->size(); ++i) {
        Graphic *graphic = overlay->graphics()->at(i);
        if (graphic->attributes()->attributeValue(kDroneIdAttr).toInt() == droneId)
            return graphic;
    }
    return nullptr;
}

static void colourArrow(Graphic *arrow, bool isActive, double headingDeg)
{
    const bool wasActive = arrow->attributes()->attributeValue(kDroneActiveAttr).toBool();
    if (wasActive == isActive) {
        if (auto *marker = dynamic_cast<MarkerSymbol *>(arrow->symbol()))
            marker->setAngle(static_cast<float>(headingDeg));
        return;
    }
    arrow->setSymbol(arrowSymbol(isActive, headingDeg, arrow));
    arrow->attributes()->replaceAttribute(kDroneActiveAttr, isActive);
}

bool drawFleetDrone(QObject *window, int droneId, const QString &name, double latDeg, double lonDeg, double headingDeg, bool isActive)
{
    Q_UNUSED(name);
    return runOnMap(window, [droneId, latDeg, lonDeg, headingDeg, isActive](MapQuickView *view) {
        GraphicsOverlay *overlay = geotagOverlay(view, kDroneOverlay);
        const Point point(lonDeg, latDeg, SpatialReference::wgs84());
        const bool active = s_selectedDroneId ? droneId == s_selectedDroneId : isActive;
        addTrailPoint(view, droneId, latDeg, lonDeg, active);

        if (Graphic *arrow = findDroneArrow(overlay, droneId)) {
            arrow->setGeometry(point);
            colourArrow(arrow, active, headingDeg);
            return;
        }

        const QVariantMap attributes{{kDroneIdAttr, droneId}, {kDroneActiveAttr, active}};
        overlay->graphics()->append(new Graphic(point, attributes, arrowSymbol(active, headingDeg, overlay), overlay));
    });
}

bool setActiveFleetDrone(QObject *window, int droneId)
{
    return runOnMap(window, [droneId](MapQuickView *view) {
        s_selectedDroneId = droneId;
        showTrail(view, droneId);
        GraphicsOverlay *overlay = geotagOverlay(view, kDroneOverlay);
        for (int i = 0; i < overlay->graphics()->size(); ++i) {
            Graphic *arrow = overlay->graphics()->at(i);
            const int id = arrow->attributes()->attributeValue(kDroneIdAttr).toInt();
            const auto *marker = dynamic_cast<MarkerSymbol *>(arrow->symbol());
            colourArrow(arrow, id == droneId, marker ? marker->angle() : 0.0);
        }
    });
}

bool drawDrone(QObject *window, double latDeg, double lonDeg)
{
    return drawFleetDrone(window, 1, QStringLiteral("Drishti"), latDeg, lonDeg, 0.0, true);
}
