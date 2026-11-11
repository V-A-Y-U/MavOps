// Drone: one red arrow at the drone's current position; every call moves the same arrow.
#include <MavOps/map/geotag/geotag.hpp>
#include <MavOps/map/geotag/internal.hpp>
#include <MavOps/map/util/symbols.hpp>

#include "Graphic.h"
#include "GraphicListModel.h"
#include "GraphicsOverlay.h"
#include "MapQuickView.h"
#include "Point.h"
#include "SpatialReference.h"

using namespace Esri::ArcGISRuntime;

bool drawDrone(QObject *window, double latDeg, double lonDeg)
{
    return runOnMap(window, [latDeg, lonDeg](MapQuickView *view) {
        GraphicsOverlay *overlay = geotagOverlay(view, kDroneOverlay);
        const Point point(lonDeg, latDeg, SpatialReference::wgs84());

        if (overlay->graphics()->size() > 0)
            overlay->graphics()->at(0)->setGeometry(point);
        else
            overlay->graphics()->append(new Graphic(point, droneSymbol(overlay), overlay));
    });
}
