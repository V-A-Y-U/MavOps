#pragma once

#include <memory>
#include <vector>
#include <QObject>
#include <QString>
#include <mavsdk.hpp>

using namespace mavsdk;

struct ParamItem {
    QString name{};
    QString type{};
    QString value{};
};

enum ParamType {
    PARAM_TYPE_INT = 0,
    PARAM_TYPE_FLOAT = 1,
    PARAM_TYPE_CUSTOM = 2
};

bool attachSubDisplayParams(QObject *window, std::shared_ptr<System> system, int droneId);
void detachSubDisplayParams(int droneId);
void detachAllSubDisplayParams();
void selectParamsDrone(int droneId);
void refreshFcParams(int droneId);
void setParamsDroneConnected(int droneId, bool connected);
void loadParamsFromFile(const QString &filePath);
void saveParamsToFile(const QString &filePath);
void setFcParamValue(int droneId, const QString &name, const QString &type, const QString &value);
void writeAllParamsToFc(int droneId);
std::vector<ParamItem> getFcParamList(int droneId);
