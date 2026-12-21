<<<<<<< HEAD
// Waypt internals: draws a drone's mission on the map.
#pragma once

#include <MavOps/map/fence/parser.hpp>
=======
// Waypt internals: turns a downloaded mission into tab rows and map points, and sends them to the tab and the map.
#pragma once

#include <MavOps/map/fence/parser.hpp>
#include <mavsdk/plugins/mission_raw/mission_raw.hpp>

#include <QPointer>
#include <QVariantList>
>>>>>>> 854cc38f476a96326df9b183df63a78e19c29181

#include <vector>

class QObject;

<<<<<<< HEAD
=======
void buildMission(const std::vector<mavsdk::MissionRaw::MissionItem> &items, QVariantList &rows,
                  std::vector<Waypt> &points);
void showRowsInTab(QPointer<QObject> view, const QVariantList &rows);
>>>>>>> 854cc38f476a96326df9b183df63a78e19c29181
void showMissionOnMap(QObject *window, const std::vector<Waypt> &points);
