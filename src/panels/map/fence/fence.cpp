// Geofence: replaces any old fence with a red-and-orange striped barrier tape outline plus unnumbered fence points, then zooms the map to it.
#include <MavOps/map/fence/fence.hpp>
#include <MavOps/map/fence/parser.hpp>
#include <MavOps/map/util/symbols.hpp>
#include <MavOps/map/util/utility.hpp>

#include "Error.h"
#include "Geometry.h"
#include "Graphic.h"
#include "GraphicListModel.h"
#include "GraphicsOverlay.h"
#include "Map.h"
#include "MapQuickView.h"
#include "MapTypes.h"
#include "Point.h"
#include "PolygonBuilder.h"
#include "SpatialReference.h"

#include <QDebug>
#include <QFuture>

using namespace Esri::ArcGISRuntime;

namespace {

bool samePoint(const Waypt &a, const Waypt &b)
{
    return a.lat_deg == b.lat_deg && a.lon_deg == b.lon_deg;
}

size_t cornerCount(const std::vector<Waypt> &fencePoints)
{
    const bool closedRing = fencePoints.size() > 1 && samePoint(fencePoints.front(), fencePoints.back());
    return closedRing ? fencePoints.size() - 1 : fencePoints.size();
}

void zoomToFence(MapQuickView *view, const Geometry &fence)
{
    const double paddingDips = 60.0;
    Map *map = view->map();
    if (!map || map->loadStatus() == LoadStatus::Loaded) {
        view->setViewpointGeometryAsync(fence, paddingDips);
        return;
    }
    QObject::connect(map, &Map::doneLoading, view, [view, fence, paddingDips](const Error &error) {
        if (error.isEmpty())
            view->setViewpointGeometryAsync(fence, paddingDips);
    }, Qt::SingleShotConnection);
}

}

bool drawGeofence(QObject *window, const std::vector<Waypt> &fencePoints)
{
    MapQuickView *view = findMapView(window);
    if (!view)
        return false;

    GraphicsOverlay *overlay = mapOverlay(view, kFenceOverlay);
    overlay->graphics()->clear();

    const size_t corners = cornerCount(fencePoints);
    if (corners < 3) {
        qWarning() << "Geofence needs at least 3 points, got" << corners;
        return true;
    }

    PolygonBuilder outline(SpatialReference::wgs84(), overlay);
    for (size_t i = 0; i < corners; ++i)
        outline.addPoint(toMapPoint(fencePoints[i]));
    overlay->graphics()->append(new Graphic(outline.toGeometry(), fenceOutlineSymbol(overlay), overlay));

    for (size_t i = 0; i < corners; ++i) {
        Symbol *point = fencePointSymbol(overlay);
        overlay->graphics()->append(new Graphic(toMapPoint(fencePoints[i]), point, overlay));
    }

    zoomToFence(view, outline.toGeometry());
    return true;
}
