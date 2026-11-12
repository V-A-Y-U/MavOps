#include <MavOps/hud/internal.hpp>
#include <QCoreApplication>
#include <QDebug>
#include <algorithm>

using namespace mavsdk;

TelemContext &get_telem_context()
{
    static TelemContext s_ctx{};
    return s_ctx;
}

TelemSlot &get_telem_slot(int droneId)
{
    int idx = std::clamp(droneId - 1, 0, 4);
    return get_telem_context().telemSlots[idx];
}

int get_active_hud_drone_id()
{
    return get_telem_context().activeDroneId;
}

void request_native_rates(Telemetry &telem)
{
    using Res = Telemetry::Result;
    telem.set_rate_attitude_euler_async(50.0, [](Res){});
    telem.set_rate_velocity_ned_async(20.0, [](Res){});
    telem.set_rate_position_async(20.0, [](Res){});
    telem.set_rate_altitude_async(20.0, [](Res){});
    telem.set_rate_fixedwing_metrics_async(20.0, [](Res){});
    telem.set_rate_battery_async(2.0, [](Res){});
    telem.set_rate_gps_info_async(5.0, [](Res){});
}

bool attachHudTelemetry(QObject *window, std::shared_ptr<System> system, int droneId)
{
    if (!window || !system || droneId < 1 || droneId > 5)
        return false;

    auto &ctx = get_telem_context();
    ctx.window = window;

    if (!ctx.hudTarget)
        ctx.hudTarget = find_hud_panel(window);

    auto &slot = get_telem_slot(droneId);
    slot.system = system;
    slot.telemetry = std::make_unique<Telemetry>(system);

    init_attitude_subscriptions(*slot.telemetry, droneId);
    init_motion_subscriptions(*slot.telemetry, droneId);
    init_status_subscriptions(*slot.telemetry, droneId);
    request_native_rates(*slot.telemetry);

    if (droneId == ctx.activeDroneId) {
        sync_hud_all_properties();
        sync_telem_graph_history(droneId);
    }

    if (!ctx.flightTimer && ctx.hudTarget) {
        QMetaObject::invokeMethod(qApp, []() {
            auto &ctx = get_telem_context();
            if (!ctx.flightTimer && ctx.hudTarget) {
                ctx.flightTimer = new QTimer(ctx.hudTarget.data());
                QObject::connect(ctx.flightTimer, &QTimer::timeout, ctx.hudTarget.data(), []() {
                    on_flight_timer_tick();
                });
                ctx.flightTimer->start(1000);
            }
        }, Qt::QueuedConnection);
    }
    return true;
}

void selectHudDrone(int droneId)
{
    if (droneId < 1 || droneId > 5)
        return;
    auto &ctx = get_telem_context();
    ctx.activeDroneId = droneId;
    sync_hud_all_properties();
    sync_telem_graph_history(droneId);
}

void detachHudTelemetry(int droneId)
{
    if (droneId < 1 || droneId > 5)
        return;
    auto &slot = get_telem_slot(droneId);
    slot.telemetry.reset();
    slot.system.reset();
}

void detachAllHudTelemetry()
{
    auto &ctx = get_telem_context();
    if (ctx.flightTimer) {
        ctx.flightTimer->stop();
        ctx.flightTimer->deleteLater();
        ctx.flightTimer = nullptr;
    }
    for (int i = 1; i <= 5; ++i)
        detachHudTelemetry(i);
    ctx.hudTarget = nullptr;
}

HudTelemetryData getHudTelemetryData(int droneId)
{
    return get_telem_slot(droneId).data;
}

void setHudTargetAltitude(double alt)
{
    auto &ctx = get_telem_context();
    auto &slot = get_telem_slot(ctx.activeDroneId);
    if (slot.data.targetAltitude != alt) {
        slot.data.targetAltitude = alt;
        update_hud_property("targetAltitude", alt);
    }
}
