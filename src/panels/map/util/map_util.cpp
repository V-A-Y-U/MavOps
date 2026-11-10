// Map utils: finds the map view, converts KML waypoints to map points, and returns a named drawing layer.
#include <MavOps/map/util/map_util.hpp>
#include <MavOps/map/fence/parser.hpp>

#include "GraphicsOverlay.h"
#include "GraphicsOverlayListModel.h"
#include "MapQuickView.h"
#include "Point.h"
#include "SpatialReference.h"

using namespace Esri::ArcGISRuntime;

MapQuickView *findMapView(QObject *window)
{
    return window ? window->findChild<MapQuickView *>("mapView") : nullptr;
}

Point toMapPoint(const Waypt &waypt)
{
    return Point(waypt.lon_deg, waypt.lat_deg, SpatialReference::wgs84());
}

GraphicsOverlay *mapOverlay(MapQuickView *view, const QString &overlayId)
{
    GraphicsOverlayListModel *overlays = view->graphicsOverlays();
    for (int i = 0; i < overlays->size(); ++i) {
        if (overlays->at(i)->overlayId() == overlayId)
            return overlays->at(i);
    }

    auto *overlay = new GraphicsOverlay(view);
    overlay->setOverlayId(overlayId);
    overlays->append(overlay);
    return overlay;
}
