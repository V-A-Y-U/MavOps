// Geotags: draws flight-path waypoints, the path joining them, their labels, survivors and the drone on the map.
#pragma once

#include <string>
#include <vector>

class QObject;
struct Waypt;

class QString;

bool drawWaypoints(QObject *window, const std::vector<Waypt> &waypoints);
bool drawFlightPath(QObject *window, const std::vector<Waypt> &waypoints);
bool labelWaypoints(QObject *window, const std::vector<Waypt> &waypoints, const std::vector<std::string> &labels);
bool drawSurvivor(QObject *window, int number, double latDeg, double lonDeg);
bool drawDrone(QObject *window, double latDeg, double lonDeg);
bool drawFleetDrone(QObject *window, int droneId, const QString &name, double latDeg, double lonDeg, double headingDeg, bool isActive);
bool setActiveFleetDrone(QObject *window, int droneId);
bool setDroneHome(int droneId, double latDeg, double lonDeg);
bool recordDroneTrail(QObject *window, int droneId, double latDeg, double lonDeg, bool isSelected);
bool showDroneTrail(QObject *window, int droneId);
