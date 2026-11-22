// Drones: one arrow per drone at its position, rotated to its heading; the selected drone is red, the rest white. Each move also records its trail.
#include <MavOps/map/geotag/geotag.hpp>
#include <MavOps/map/geotag/internal.hpp>
#include <MavOps/map/util/symbols.hpp>
#include <MavOps/map/util/utility.hpp>

#include "AttributeListModel.h"
#include "Graphic.h"
#include "GraphicListModel.h"
#include "GraphicsOverlay.h"
#include "MapQuickView.h"
#include "MarkerSymbol.h"
#include "Point.h"
#include "SpatialReference.h"

#include <QFuture>
#include <QVariantMap>
#include <cmath>
#include <map>

using namespace Esri::ArcGISRuntime;

const QString kDroneIdAttr = QStringLiteral("droneId");
const QString kDroneActiveAttr = QStringLiteral("isActive");

static int s_selectedDroneId = 0;
static int s_pendingCenterDroneId = 0;

struct DroneHomePoint {
    double lat{0.0};
    double lon{0.0};
    bool valid{false};
};

static std::map<int, DroneHomePoint> s_droneHomes;

static double calculateDistanceMeters(double lat1, double lon1, double lat2, double lon2)
{
    constexpr double kPi = 3.14159265358979323846;
    constexpr double R = 6371000.0; // Mean Earth radius in meters
    const double dLat = (lat2 - lat1) * (kPi / 180.0);
    const double dLon = (lon2 - lon1) * (kPi / 180.0);
    const double rlat1 = lat1 * (kPi / 180.0);
    const double rlat2 = lat2 * (kPi / 180.0);

    const double a = std::sin(dLat / 2.0) * std::sin(dLat / 2.0) +
                     std::cos(rlat1) * std::cos(rlat2) *
                     std::sin(dLon / 2.0) * std::sin(dLon / 2.0);
    const double c = 2.0 * std::atan2(std::sqrt(a), std::sqrt(1.0 - a));
    return R * c;
}

bool setDroneHome(int droneId, double latDeg, double lonDeg)
{
    if (std::abs(latDeg) < 1e-6 && std::abs(lonDeg) < 1e-6)
        return false;
    s_droneHomes[droneId] = {latDeg, lonDeg, true};
    return true;
}

static void centerMapOnDrone(MapQuickView *view, const Point &point)
{
    if (!view || !point.isValid() || point.isEmpty())
        return;
    if (std::abs(point.x()) < 1e-6 && std::abs(point.y()) < 1e-6)
        return;
    const Point center(point.x(), point.y(), SpatialReference::wgs84());
    view->setViewpointCenterAsync(center);
}

static Symbol *arrowSymbol(bool isActive, double headingDeg, QObject *parent)
{
    Symbol *symbol = droneSymbol(isActive, parent);
    if (auto *marker = dynamic_cast<MarkerSymbol *>(symbol))
        marker->setAngle(static_cast<float>(headingDeg));
    return symbol;
}

static Graphic *findDroneArrow(GraphicsOverlay *overlay, int droneId)
{
    if (!overlay || !overlay->graphics())
        return nullptr;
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
        if (s_selectedDroneId == 0 && isActive)
            s_selectedDroneId = droneId;

        if (!s_droneHomes[droneId].valid && (std::abs(latDeg) > 1e-6 || std::abs(lonDeg) > 1e-6)) {
            s_droneHomes[droneId] = {latDeg, lonDeg, true};
        }

        double homeDist = 0.0;
        if (s_droneHomes[droneId].valid) {
            homeDist = calculateDistanceMeters(s_droneHomes[droneId].lat, s_droneHomes[droneId].lon, latDeg, lonDeg);
        }

        const bool active = s_selectedDroneId ? (droneId == s_selectedDroneId) : isActive;
        if (active) {
            if (auto *mapPanel = view->parent()) {
                mapPanel->setProperty("latitude", latDeg);
                mapPanel->setProperty("longitude", lonDeg);
                mapPanel->setProperty("homeDistance", homeDist);
            }
        }
        addTrailPoint(view, droneId, latDeg, lonDeg, active);

        GraphicsOverlay *topDroneOverlay = geotagOverlay(view, kDroneOverlay);
        GraphicsOverlay *fleetOverlay = geotagOverlay(view, kFleetDroneOverlay);

        GraphicsOverlay *targetOverlay = active ? topDroneOverlay : fleetOverlay;
        GraphicsOverlay *otherOverlay = active ? fleetOverlay : topDroneOverlay;

        if (Graphic *oldArrow = findDroneArrow(otherOverlay, droneId)) {
            otherOverlay->graphics()->removeOne(oldArrow);
            delete oldArrow;
        }

        const Point point(lonDeg, latDeg, SpatialReference::wgs84());
        if (Graphic *arrow = findDroneArrow(targetOverlay, droneId)) {
            arrow->setGeometry(point);
            colourArrow(arrow, active, headingDeg);
        } else {
            const QVariantMap attributes{{kDroneIdAttr, droneId}, {kDroneActiveAttr, active}};
            auto *newArrow = new Graphic(point, attributes, arrowSymbol(active, headingDeg, targetOverlay), targetOverlay);
            newArrow->setZIndex(active ? 1 : 0);
            targetOverlay->graphics()->append(newArrow);
        }

        if (active && s_pendingCenterDroneId == droneId) {
            centerMapOnDrone(view, point);
            s_pendingCenterDroneId = 0;
        }
    });
}

bool setActiveFleetDrone(QObject *window, int droneId)
{
    return runOnMap(window, [droneId](MapQuickView *view) {
        s_selectedDroneId = droneId;
        s_pendingCenterDroneId = droneId;
        showTrail(view, droneId);

        GraphicsOverlay *topDroneOverlay = geotagOverlay(view, kDroneOverlay);
        GraphicsOverlay *fleetOverlay = geotagOverlay(view, kFleetDroneOverlay);

        for (int i = topDroneOverlay->graphics()->size() - 1; i >= 0; --i) {
            Graphic *arrow = topDroneOverlay->graphics()->at(i);
            const int id = arrow->attributes()->attributeValue(kDroneIdAttr).toInt();
            if (id != droneId) {
                Geometry geom = arrow->geometry();
                const auto *marker = dynamic_cast<MarkerSymbol *>(arrow->symbol());
                double angle = marker ? marker->angle() : 0.0;
                topDroneOverlay->graphics()->removeAt(i);
                delete arrow;

                const QVariantMap attributes{{kDroneIdAttr, id}, {kDroneActiveAttr, false}};
                auto *fleetArrow = new Graphic(geom, attributes, arrowSymbol(false, angle, fleetOverlay), fleetOverlay);
                fleetArrow->setZIndex(0);
                fleetOverlay->graphics()->append(fleetArrow);
            }
        }

        for (int i = 0; i < fleetOverlay->graphics()->size(); ++i) {
            Graphic *arrow = fleetOverlay->graphics()->at(i);
            const int id = arrow->attributes()->attributeValue(kDroneIdAttr).toInt();
            if (id == droneId) {
                Geometry geom = arrow->geometry();
                const auto *marker = dynamic_cast<MarkerSymbol *>(arrow->symbol());
                double angle = marker ? marker->angle() : 0.0;
                fleetOverlay->graphics()->removeAt(i);
                delete arrow;

                const QVariantMap attributes{{kDroneIdAttr, droneId}, {kDroneActiveAttr, true}};
                auto *topArrow = new Graphic(geom, attributes, arrowSymbol(true, angle, topDroneOverlay), topDroneOverlay);
                topArrow->setZIndex(1);
                topDroneOverlay->graphics()->append(topArrow);
                break;
            }
        }

        if (Graphic *arrow = findDroneArrow(topDroneOverlay, droneId)) {
            const auto *marker = dynamic_cast<MarkerSymbol *>(arrow->symbol());
            colourArrow(arrow, true, marker ? marker->angle() : 0.0);
            Point pt(arrow->geometry());
            double homeDist = 0.0;
            if (s_droneHomes[droneId].valid) {
                homeDist = calculateDistanceMeters(s_droneHomes[droneId].lat, s_droneHomes[droneId].lon, pt.y(), pt.x());
            }
            if (auto *mapPanel = view->parent()) {
                mapPanel->setProperty("latitude", pt.y());
                mapPanel->setProperty("longitude", pt.x());
                mapPanel->setProperty("homeDistance", homeDist);
            }
            if (pt.isValid() && !pt.isEmpty() && (std::abs(pt.x()) > 1e-6 || std::abs(pt.y()) > 1e-6)) {
                centerMapOnDrone(view, pt);
                s_pendingCenterDroneId = 0;
            }
        }

        ensureLayerOrder(view);
    });
}

bool drawDrone(QObject *window, double latDeg, double lonDeg)
{
    return drawFleetDrone(window, 1, QStringLiteral("Drishti"), latDeg, lonDeg, 0.0, true);
}
