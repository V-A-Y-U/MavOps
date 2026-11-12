#pragma once

#include <MavOps/flog/flog.hpp>
#include <mavsdk/mavsdk.hpp>
#include <deque>
#include <memory>
#include <mutex>
#include <QPointer>
#include <QString>

using namespace mavsdk;

struct FlogSlot {
    std::deque<QString> logBuffer{};
    std::mutex mutex{};
};

struct FlogContext {
    FlogSlot flogSlots[5]{};
    int activeDroneId{1};
    QPointer<QObject> target{nullptr};
    bool initialized{false};
};

FlogContext &get_flog_context();
FlogSlot &get_flog_slot(int droneId);
QObject *find_flog_view(QObject *root);
