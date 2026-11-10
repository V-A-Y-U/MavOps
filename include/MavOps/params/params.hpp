#pragma once

#include <memory>
#include <vector>
#include <QString>

class QObject;

namespace mavsdk {
class System;
}

// Parameter item struct
struct ParamItem {
    QString name{};
    QString type{};
    QString value{};
};

// Parameter data type enum
enum ParamType {
    PARAM_TYPE_INT = 0,
    PARAM_TYPE_FLOAT = 1,
    PARAM_TYPE_CUSTOM = 2
};

// Main entry point: attaches FC parameter syncing to the sub-display panel inside window
bool attachSubDisplayParams(QObject *window, std::shared_ptr<mavsdk::System> system);

// Disconnects and stops parameter syncing
void detachSubDisplayParams();

// Triggers an asynchronous refresh of all parameters from the FC
void refreshFcParams();

// Returns a snapshot copy of the current parameter list
std::vector<ParamItem> getFcParamList();
