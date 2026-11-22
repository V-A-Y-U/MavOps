// Drone trails: every drone's path is recorded (a point each time it moves 1 m); only the selected drone's trail is drawn.
#include <MavOps/map/geotag/geotag.hpp>
#include <MavOps/map/geotag/internal.hpp>
#include <MavOps/map/util/symbols.hpp>

#include "AngularUnit.h"
#include "GeodeticDistanceResult.h"
#include "GeometryEngine.h"
#include "Graphic.h"
#include "GraphicListModel.h"
#include "GraphicsOverlay.h"
#include "LinearUnit.h"
#include "MapQuickView.h"
#include "Point.h"
#include "PolylineBuilder.h"
#include "SpatialReference.h"

#include <map>

using namespace Esri::ArcGISRuntime;

struct DroneTrail {
    PolylineBuilder *path = nullptr;
    Point lastPoint;
};

const double kTrailStepMetres = 1.0;

static std::map<int, DroneTrail> s_trails;
static int s_shownTrailId = 0;

static double metresBetween(const Point &a, const Point &b)
{
    return GeometryEngine::distanceGeodetic(a, b, LinearUnit(LinearUnitId::Meters),
                                            AngularUnit(AngularUnitId::Degrees), GeodeticCurveType::Geodesic)
        .distance();
}

void showTrail(MapQuickView *view, int droneId)
{
    s_shownTrailId = droneId;
    GraphicsOverlay *overlay = geotagOverlay(view, kTrailOverlay);
    const auto found = s_trails.find(droneId);
    const Geometry line = found != s_trails.end() ? found->second.path->toGeometry()
                                                  : Geometry(PolylineBuilder(SpatialReference::wgs84()).toGeometry());

    if (overlay->graphics()->size() > 0) {
        overlay->graphics()->at(0)->setGeometry(line);
        return;
    }
    auto *trailGraphic = new Graphic(line, droneTrailSymbol(overlay), overlay);
    trailGraphic->setZIndex(0);
    overlay->graphics()->append(trailGraphic);
}

void addTrailPoint(MapQuickView *view, int droneId, double latDeg, double lonDeg, bool isSelected)
{
    DroneTrail &trail = s_trails[droneId];
    if (!trail.path)
        trail.path = new PolylineBuilder(SpatialReference::wgs84(), view);

    const Point point(lonDeg, latDeg, SpatialReference::wgs84());
    const bool moved = trail.lastPoint.isEmpty() || metresBetween(trail.lastPoint, point) >= kTrailStepMetres;
    if (moved) {
        trail.path->addPoint(point);
        trail.lastPoint = point;
    }

    if (isSelected && (moved || s_shownTrailId != droneId))
        showTrail(view, droneId);
}

bool recordDroneTrail(QObject *window, int droneId, double latDeg, double lonDeg, bool isSelected)
{
    return runOnMap(window, [droneId, latDeg, lonDeg, isSelected](MapQuickView *view) {
        addTrailPoint(view, droneId, latDeg, lonDeg, isSelected);
    });
}

bool showDroneTrail(QObject *window, int droneId)
{
    return runOnMap(window, [droneId](MapQuickView *view) { showTrail(view, droneId); });
}
