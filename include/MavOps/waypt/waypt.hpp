#pragma once

#include <mavsdk.hpp>
#include <memory>
#include <QObject>

void attachSubDisplayWaypt(QObject *window, std::shared_ptr<mavsdk::System> system, int droneId);
void selectWayptDrone(int droneId);
void setWayptDroneConnected(int droneId, bool connected);
