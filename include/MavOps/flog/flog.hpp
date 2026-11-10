#pragma once

#include <memory>
#include <QObject>
#include <QString>

namespace mavsdk {
class System;
}

void initMavsdkLogging();
bool attachSubDisplayFlog(QObject *window, std::shared_ptr<mavsdk::System> system);
void detachSubDisplayFlog();
void appendFlogMessage(const QString &msg);
