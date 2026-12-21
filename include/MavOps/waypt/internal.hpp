// Waypt internals: draws a drone's mission on the map.
#pragma once

#include <MavOps/map/fence/parser.hpp>

#include <vector>

class QObject;

void showMissionOnMap(QObject *window, const std::vector<Waypt> &points);
