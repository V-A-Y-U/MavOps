#include <MavOps/map/util/utility.hpp>
#include <MavOps/map/geotag/internal.hpp>
#include <MavOps/map/fence/parser.hpp>

#include "GraphicsOverlay.h"
#include "GraphicsOverlayListModel.h"
#include "MapQuickView.h"
#include "Point.h"
#include "SpatialReference.h"

#include <QStringList>

using namespace Esri::ArcGISRuntime;

MapQuickView *findMapView(QObject *window)
{
    return window ? window->findChild<MapQuickView *>("mapView") : nullptr;
}

Point toMapPoint(const Waypt &waypt)
{
    return Point(waypt.lon_deg, waypt.lat_deg, SpatialReference::wgs84());
}

void ensureLayerOrder(MapQuickView *view)
{
    if (!view)
        return;

    GraphicsOverlayListModel *overlays = view->graphicsOverlays();
    if (!overlays)
        return;

    static const QStringList s_managedLayers = {
        kTrailOverlay,
        kFenceOverlay,
        kFlightPathOverlay,
        kWaypointOverlay,
        kWaypointLabelOverlay,
        kSurvivorOverlay,
        kFleetDroneOverlay,
        kDroneOverlay
    };

    for (int i = 0; i < s_managedLayers.size(); ++i) {
        const QString &id = s_managedLayers[i];
        int foundIdx = -1;
        for (int j = 0; j < overlays->size(); ++j) {
            if (overlays->at(j)->overlayId() == id) {
                foundIdx = j;
                break;
            }
        }
        if (foundIdx == -1) {
            auto *overlay = new GraphicsOverlay(view);
            overlay->setOverlayId(id);
            if (i < overlays->size())
                overlays->insert(i, overlay);
            else
                overlays->append(overlay);
        } else if (foundIdx != i) {
            overlays->move(foundIdx, i);
        }
    }

    // Always keep kTrailOverlay at the bottom (index 0) beneath all other map symbols
    for (int j = 0; j < overlays->size(); ++j) {
        if (overlays->at(j)->overlayId() == kTrailOverlay) {
            if (j != 0)
                overlays->move(j, 0);
            break;
        }
    }
    // Always keep kDroneOverlay (selected drone and its symbol) at the very top
    for (int j = 0; j < overlays->size(); ++j) {
        if (overlays->at(j)->overlayId() == kDroneOverlay) {
            if (j != overlays->size() - 1)
                overlays->move(j, overlays->size() - 1);
            break;
        }
    }
}

GraphicsOverlay *mapOverlay(MapQuickView *view, const QString &overlayId)
{
    ensureLayerOrder(view);
    GraphicsOverlayListModel *overlays = view->graphicsOverlays();
    for (int i = 0; i < overlays->size(); ++i) {
        if (overlays->at(i)->overlayId() == overlayId)
            return overlays->at(i);
    }

    auto *overlay = new GraphicsOverlay(view);
    overlay->setOverlayId(overlayId);
    overlays->append(overlay);
    ensureLayerOrder(view);
    return overlay;
}
