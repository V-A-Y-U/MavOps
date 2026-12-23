#pragma once

#include <mavsdk.hpp>
#include <memory>
#include <QObject>

using namespace mavsdk;

void attachSubDisplayWaypt(QObject *window, std::shared_ptr<System> system, int droneId);
void selectWayptDrone(int droneId);
void setWayptDroneConnected(int droneId, bool connected);
