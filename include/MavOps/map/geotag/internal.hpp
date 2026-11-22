// Geotag internals: the drawing layers (bottom to top) and a helper that runs map work on the UI thread.
#pragma once

#include <MavOps/map/util/utility.hpp>

#include <QString>

#include <functional>

class QObject;

namespace Esri::ArcGISRuntime {
class GraphicsOverlay;
class MapQuickView;
}

inline const QString kTrailOverlay = "droneTrail";
inline const QString kFlightPathOverlay = "flightPath";
inline const QString kWaypointOverlay = "waypoints";
inline const QString kWaypointLabelOverlay = "waypointLabels";
inline const QString kSurvivorOverlay = "survivors";
inline const QString kFleetDroneOverlay = "fleetDrones";
inline const QString kDroneOverlay = "drone";
inline const QString kSelectedDroneOverlay = "drone";

bool runOnMap(QObject *window, std::function<void(Esri::ArcGISRuntime::MapQuickView *)> task);
Esri::ArcGISRuntime::GraphicsOverlay *geotagOverlay(Esri::ArcGISRuntime::MapQuickView *view, const QString &overlayId);
void addTrailPoint(Esri::ArcGISRuntime::MapQuickView *view, int droneId, double latDeg, double lonDeg, bool isSelected);
void showTrail(Esri::ArcGISRuntime::MapQuickView *view, int droneId);
