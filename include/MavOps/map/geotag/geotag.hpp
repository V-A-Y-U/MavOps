// Geotags: draws flight-path waypoints, the path joining them, their labels, survivors and the drone on the map.
#pragma once

#include <string>
#include <vector>

class QObject;
struct Waypt;

bool drawWaypoints(QObject *window, const std::vector<Waypt> &waypoints);
bool drawFlightPath(QObject *window, const std::vector<Waypt> &waypoints);
bool labelWaypoints(QObject *window, const std::vector<Waypt> &waypoints, const std::vector<std::string> &labels);
bool drawSurvivor(QObject *window, int number, double latDeg, double lonDeg);
bool drawDrone(QObject *window, double latDeg, double lonDeg);
