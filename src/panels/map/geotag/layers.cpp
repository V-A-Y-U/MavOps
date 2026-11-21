// Geotag layers: creates the layers in a fixed order and moves map work onto the UI thread.
#include <MavOps/map/geotag/internal.hpp>
#include <MavOps/map/util/utility.hpp>

#include "GraphicsOverlay.h"
#include "MapQuickView.h"

#include <QDebug>

using namespace Esri::ArcGISRuntime;

bool runOnMap(QObject *window, std::function<void(MapQuickView *)> task)
{
    if (!window)
        return false;

    QMetaObject::invokeMethod(window, [window, task]() {
        MapQuickView *view = findMapView(window);
        if (view)
            task(view);
        else
            qWarning() << "Map view not found: nothing was drawn.";
    });
    return true;
}

GraphicsOverlay *geotagOverlay(MapQuickView *view, const QString &overlayId)
{
    for (const QString &id : {kFlightPathOverlay, kWaypointOverlay, kWaypointLabelOverlay, kSurvivorOverlay, kTrailOverlay, kDroneOverlay})
        mapOverlay(view, id);
    return mapOverlay(view, overlayId);
}
