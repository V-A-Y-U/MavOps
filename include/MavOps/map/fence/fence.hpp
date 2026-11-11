#pragma once

#include <vector>

class QObject;
struct Waypt;

bool drawGeofence(QObject *window, const std::vector<Waypt> &fencePoints);
