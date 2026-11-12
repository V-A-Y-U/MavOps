#include <MavOps/flog/internal.hpp>
#include <algorithm>
#include <QMetaObject>
#include <QStringList>
#include <QVariant>

using namespace mavsdk;

FlogContext &get_flog_context()
{
    static FlogContext s_ctx{};
    return s_ctx;
}

FlogSlot &get_flog_slot(int droneId)
{
    int idx = std::clamp(droneId - 1, 0, 4);
    return get_flog_context().flogSlots[idx];
}

QObject *find_flog_view(QObject *root)
{
    if (!root)
        return nullptr;
    if (root->objectName() == QLatin1String("flightLogView"))
        return root;
    QObject *target = root->findChild<QObject *>(QStringLiteral("flightLogView"));
    if (target)
        return target;
    const auto children = root->findChildren<QObject *>();
    for (auto *child : children) {
        if (child->objectName() == QLatin1String("flightLogView"))
            return child;
    }
    return nullptr;
}

void appendFlogMessage(int droneId, const QString &msg)
{
    if (droneId < 1 || droneId > 5)
        return;
    auto &slot = get_flog_slot(droneId);
    {
        std::lock_guard<std::mutex> lock(slot.mutex);
        slot.logBuffer.push_back(msg);
        if (slot.logBuffer.size() > 1000)
            slot.logBuffer.pop_front();
    }

    auto &ctx = get_flog_context();
    if (droneId == ctx.activeDroneId && ctx.target) {
        QPointer<QObject> target = ctx.target;
        QMetaObject::invokeMethod(target, [target, msg]() {
            if (target)
                QMetaObject::invokeMethod(target.data(), "appendLog", Q_ARG(QVariant, msg));
        }, Qt::QueuedConnection);
    }
}

void selectFlogDrone(int droneId)
{
    if (droneId < 1 || droneId > 5)
        return;
    auto &ctx = get_flog_context();
    ctx.activeDroneId = droneId;
    if (!ctx.target)
        return;

    auto &slot = get_flog_slot(droneId);
    QStringList lines;
    {
        std::lock_guard<std::mutex> lock(slot.mutex);
        lines.reserve(static_cast<qsizetype>(slot.logBuffer.size()));
        for (const auto &item : slot.logBuffer)
            lines.append(item);
    }

    QPointer<QObject> target = ctx.target;
    QMetaObject::invokeMethod(target, [target, lines]() {
        if (target)
            QMetaObject::invokeMethod(target.data(), "setLogLines", Q_ARG(QVariant, QVariant::fromValue(lines)));
    }, Qt::QueuedConnection);
}

void resetFlog(int droneId)
{
    if (droneId < 1 || droneId > 5)
        return;
    auto &slot = get_flog_slot(droneId);
    {
        std::lock_guard<std::mutex> lock(slot.mutex);
        slot.logBuffer.clear();
    }

    auto &ctx = get_flog_context();
    if (droneId == ctx.activeDroneId && ctx.target) {
        QPointer<QObject> target = ctx.target;
        QMetaObject::invokeMethod(target, [target]() {
            if (target)
                QMetaObject::invokeMethod(target.data(), "setLogLines", Q_ARG(QVariant, QVariant::fromValue(QStringList{})));
        }, Qt::QueuedConnection);
    }
}

bool attachSubDisplayFlog(QObject *window, std::shared_ptr<System> system, int droneId)
{
    Q_UNUSED(system);
    if (!window || droneId < 1 || droneId > 5)
        return false;

    auto &ctx = get_flog_context();
    if (!ctx.target)
        ctx.target = find_flog_view(window);

    if (droneId == ctx.activeDroneId)
        selectFlogDrone(droneId);
    return true;
}

void detachSubDisplayFlog(int droneId)
{
    Q_UNUSED(droneId);
}

void detachAllSubDisplayFlog()
{
    auto &ctx = get_flog_context();
    ctx.target = nullptr;
}
