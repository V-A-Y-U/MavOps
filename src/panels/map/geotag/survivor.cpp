// Survivors: a green inverted triangle with "Survivor N" above it; the same number again moves its marker.
#include <MavOps/map/geotag/geotag.hpp>
#include <MavOps/map/geotag/internal.hpp>
#include <MavOps/map/util/symbols.hpp>

#include "AttributeListModel.h"
#include "Graphic.h"
#include "GraphicListModel.h"
#include "GraphicsOverlay.h"
#include "MapQuickView.h"
#include "Point.h"
#include "SpatialReference.h"

#include <QVariantMap>

using namespace Esri::ArcGISRuntime;

const QString kSurvivorNumber = "survivor";

bool moveSurvivor(GraphicsOverlay *overlay, int number, const Point &point)
{
    bool moved = false;
    for (int i = 0; i < overlay->graphics()->size(); ++i) {
        Graphic *graphic = overlay->graphics()->at(i);
        if (graphic->attributes()->attributeValue(kSurvivorNumber).toInt() == number) {
            graphic->setGeometry(point);
            moved = true;
        }
    }
    return moved;
}

bool drawSurvivor(QObject *window, int number, double latDeg, double lonDeg)
{
    return runOnMap(window, [number, latDeg, lonDeg](MapQuickView *view) {
        GraphicsOverlay *overlay = geotagOverlay(view, kSurvivorOverlay);
        const Point point(lonDeg, latDeg, SpatialReference::wgs84());
        if (moveSurvivor(overlay, number, point))
            return;

        const QVariantMap attributes{{kSurvivorNumber, number}};
        const QString text = QString("Survivor %1").arg(number);
        overlay->graphics()->append(new Graphic(point, attributes, survivorSymbol(overlay), overlay));
        overlay->graphics()->append(new Graphic(point, attributes, survivorLabelSymbol(text, overlay), overlay));
    });
}
