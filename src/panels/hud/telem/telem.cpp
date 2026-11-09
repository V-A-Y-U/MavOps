#include "telem_internal.hpp"

#include <QCoreApplication>
#include <QDebug>

TelemContext &get_telem_context()
{
    static TelemContext s_ctx{};
    return s_ctx;
}

void request_native_rates(mavsdk::Telemetry &telem)
{
    using Res = mavsdk::Telemetry::Result;
    telem.set_rate_attitude_euler_async(50.0, [](Res){});
    telem.set_rate_velocity_ned_async(20.0, [](Res){});
    telem.set_rate_position_async(20.0, [](Res){});
    telem.set_rate_altitude_async(20.0, [](Res){});
    telem.set_rate_fixedwing_metrics_async(20.0, [](Res){});
    telem.set_rate_battery_async(2.0, [](Res){});
    telem.set_rate_gps_info_async(5.0, [](Res){});
}

bool attachHudTelemetry(QObject *window, std::shared_ptr<mavsdk::System> system)
{
    if (!window || !system) {
        qWarning() << "attachHudTelemetry: Invalid window or system pointer.";
        return false;
    }

    QObject *hud = find_hud_panel(window);
    if (!hud) {
        qWarning() << "attachHudTelemetry: HUDPanel object not found in window hierarchy.";
        return false;
    }

    auto &ctx = get_telem_context();
    ctx.hudTarget = hud;
    ctx.system = system;
    ctx.telemetry = std::make_unique<mavsdk::Telemetry>(system);

    sync_hud_all_properties();

    init_attitude_subscriptions(*ctx.telemetry);
    init_motion_subscriptions(*ctx.telemetry);
    init_status_subscriptions(*ctx.telemetry);

    request_native_rates(*ctx.telemetry);

    if (!ctx.flightTimer) {
        ctx.flightTimer = new QTimer(hud);
        QObject::connect(ctx.flightTimer, &QTimer::timeout, hud, []() {
            on_flight_timer_tick();
        });
        ctx.flightTimer->start(1000);
    }

    QObject::connect(hud, &QObject::destroyed, []() {
        detachHudTelemetry();
    });
    if (qApp) {
        QObject::connect(qApp, &QCoreApplication::aboutToQuit, []() {
            detachHudTelemetry();
        });
    }

    qInfo() << "attachHudTelemetry: Subscribed to MAVLink telemetry at native rate.";
    return true;
}

void detachHudTelemetry()
{
    auto &ctx = get_telem_context();
    stop_flight_timer();
    if (ctx.flightTimer) {
        ctx.flightTimer->stop();
        ctx.flightTimer->deleteLater();
        ctx.flightTimer = nullptr;
    }
    ctx.telemetry.reset();
    ctx.system.reset();
    ctx.hudTarget = nullptr;
}

HudTelemetryData getHudTelemetryData()
{
    return get_telem_context().data;
}

QString calculateFlightTime()
{
    return calculate_flight_time();
}

void setHudTargetAltitude(double alt)
{
    auto &ctx = get_telem_context();
    if (ctx.data.targetAltitude != alt) {
        ctx.data.targetAltitude = alt;
        update_hud_property("targetAltitude", alt);
    }
}
