#include <MavOps/hud/internal.hpp>
#include <QMetaObject>
#include <QVariant>
#include <algorithm>

using namespace mavsdk;

QObject *find_telem_graph_view(QObject *root)
{
    if (!root)
        return nullptr;
    if (root->objectName() == QLatin1String("telemGraphView"))
        return root;
    QObject *target = root->findChild<QObject *>(QStringLiteral("telemGraphView"));
    if (target)
        return target;
    const auto children = root->findChildren<QObject *>();
    for (auto *child : children) {
        if (child->objectName() == QLatin1String("telemGraphView"))
            return child;
    }
    return nullptr;
}

static void push_history_sample(QVariantList &list, double val)
{
    list.append(val);
    if (list.size() > 60)
        list.removeFirst();
}

void record_telemetry_history_sample(int droneId)
{
    if (droneId < 1 || droneId > 5)
        return;
    auto &slot = get_telem_slot(droneId);
    if (!slot.system && !slot.telemetry)
        return;

    push_history_sample(slot.history.alt, slot.data.altitude);
    push_history_sample(slot.history.vel, slot.data.groundspeed);
    push_history_sample(slot.history.bat, slot.data.batteryVoltage);
    push_history_sample(slot.history.hdg, slot.data.heading);
    push_history_sample(slot.history.pitch, slot.data.pitch);
    push_history_sample(slot.history.roll, slot.data.roll);
}

void record_all_drones_telemetry_history()
{
    for (int i = 1; i <= 5; ++i)
        record_telemetry_history_sample(i);
}

void sync_telem_graph_history(int droneId)
{
    if (droneId < 1 || droneId > 5)
        return;

    auto &ctx = get_telem_context();
    if (!ctx.telemGraphTarget && ctx.window)
        ctx.telemGraphTarget = find_telem_graph_view(ctx.window);

    QObject *target = ctx.telemGraphTarget.data();
    if (!target)
        return;

    auto &slot = get_telem_slot(droneId);
    QVariant alt = QVariant::fromValue(slot.history.alt);
    QVariant vel = QVariant::fromValue(slot.history.vel);
    QVariant bat = QVariant::fromValue(slot.history.bat);
    QVariant hdg = QVariant::fromValue(slot.history.hdg);
    QVariant pitch = QVariant::fromValue(slot.history.pitch);
    QVariant roll = QVariant::fromValue(slot.history.roll);

    QMetaObject::invokeMethod(target, "setHistory",
        Qt::QueuedConnection,
        Q_ARG(QVariant, alt),
        Q_ARG(QVariant, vel),
        Q_ARG(QVariant, bat),
        Q_ARG(QVariant, hdg),
        Q_ARG(QVariant, pitch),
        Q_ARG(QVariant, roll));
}

void on_flight_timer_tick()
{
    for (int i = 1; i <= 5; ++i)
        calculateFlightTime(i);

    record_all_drones_telemetry_history();
    sync_telem_graph_history(get_active_hud_drone_id());
}
