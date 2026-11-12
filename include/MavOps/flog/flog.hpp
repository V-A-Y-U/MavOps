#pragma once

#include <memory>
#include <QObject>
#include <QString>
#include <mavsdk.hpp>

using namespace mavsdk;

void initMavsdkLogging();
bool attachSubDisplayFlog(QObject *window, std::shared_ptr<System> system, int droneId);
void detachSubDisplayFlog(int droneId);
void detachAllSubDisplayFlog();
void selectFlogDrone(int droneId);
void resetFlog(int droneId);
void appendFlogMessage(int droneId, const QString &msg);
void appendGlobalFlog(const QString &msg);
