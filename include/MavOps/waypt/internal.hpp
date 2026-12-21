// Waypt internals: turns a downloaded mission into tab rows and map points, and sends them to the tab and the map.
#pragma once

#include <MavOps/map/fence/parser.hpp>
#include <mavsdk/plugins/mission_raw/mission_raw.hpp>

#include <QPointer>
#include <QVariantList>

#include <vector>

class QObject;

void buildMission(const std::vector<mavsdk::MissionRaw::MissionItem> &items, QVariantList &rows,
                  std::vector<Waypt> &points);
void showRowsInTab(QPointer<QObject> view, const QVariantList &rows);
void showMissionOnMap(QObject *window, const std::vector<Waypt> &points);
