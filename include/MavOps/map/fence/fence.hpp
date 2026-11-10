// Geofence: draws the fence outline and numbered fence points from the KML waypoints, and zooms to them.
#pragma once

#include <vector>

class QObject;
struct Waypt;

bool drawGeofence(QObject *window, const std::vector<Waypt> &fencePoints);
