#pragma once

#include <memory>
#include <vector>
#include <QString>
#include <mavsdk.hpp>

class QObject;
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

bool attachSubDisplayParams(QObject *window, std::shared_ptr<System> system);
void detachSubDisplayParams();
void refreshFcParams();

std::vector<ParamItem> getFcParamList();
