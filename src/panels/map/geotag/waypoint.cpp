// Waypoints: orange circles on the flight path, the dashed loop joining them (last back to first), and the label inside each circle.
#include <MavOps/map/geotag/geotag.hpp>
#include <MavOps/map/geotag/internal.hpp>
#include <MavOps/map/fence/parser.hpp>
#include <MavOps/map/util/symbols.hpp>
#include <MavOps/map/util/utility.hpp>

#include "Graphic.h"
#include "GraphicListModel.h"
#include "GraphicsOverlay.h"
#include "MapQuickView.h"
#include "Point.h"
#include "PolylineBuilder.h"
#include "SpatialReference.h"

#include <QDebug>

#include <algorithm>

using namespace Esri::ArcGISRuntime;

bool drawWaypoints(QObject *window, const std::vector<Waypt> &waypoints)
{
    return runOnMap(window, [waypoints](MapQuickView *view) {
        GraphicsOverlay *overlay = geotagOverlay(view, kWaypointOverlay);
        overlay->graphics()->clear();

        Symbol *circle = waypointSymbol(overlay);
        for (const Waypt &waypt : waypoints)
            overlay->graphics()->append(new Graphic(toMapPoint(waypt), circle, overlay));
    });
}

bool drawFlightPath(QObject *window, const std::vector<Waypt> &waypoints)
{
    return runOnMap(window, [waypoints](MapQuickView *view) {
        GraphicsOverlay *overlay = geotagOverlay(view, kFlightPathOverlay);
        overlay->graphics()->clear();
        if (waypoints.size() < 2)
            return;

        PolylineBuilder path(SpatialReference::wgs84(), overlay);
        for (const Waypt &waypt : waypoints)
            path.addPoint(toMapPoint(waypt));
        path.addPoint(toMapPoint(waypoints.front()));
        overlay->graphics()->append(new Graphic(path.toGeometry(), flightPathSymbol(overlay), overlay));
    });
}

bool labelWaypoints(QObject *window, const std::vector<Waypt> &waypoints, const std::vector<std::string> &labels)
{
    return runOnMap(window, [waypoints, labels](MapQuickView *view) {
        GraphicsOverlay *overlay = geotagOverlay(view, kWaypointLabelOverlay);
        overlay->graphics()->clear();
        if (waypoints.size() != labels.size())
            qWarning() << "Waypoint labels:" << labels.size() << "labels for" << waypoints.size() << "waypoints.";

        const size_t count = std::min(waypoints.size(), labels.size());
        for (size_t i = 0; i < count; ++i) {
            Symbol *label = waypointLabelSymbol(QString::fromStdString(labels[i]), overlay);
            overlay->graphics()->append(new Graphic(toMapPoint(waypoints[i]), label, overlay));
        }
    });
}
