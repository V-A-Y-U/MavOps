#include "telem_internal.hpp"

#include <algorithm>
#include <cmath>
#include <QDebug>

namespace {

QString flight_mode_to_string(mavsdk::Telemetry::FlightMode mode)
{
    using FM = mavsdk::Telemetry::FlightMode;
    switch (mode) {
        case FM::Ready:          return QStringLiteral("Ready");
        case FM::Takeoff:        return QStringLiteral("Takeoff");
        case FM::Hold:           return QStringLiteral("Hold");
        case FM::Mission:        return QStringLiteral("Mission");
        case FM::ReturnToLaunch: return QStringLiteral("RTL");
        case FM::Land:           return QStringLiteral("Land");
        case FM::Offboard:       return QStringLiteral("Offboard");
        case FM::FollowMe:       return QStringLiteral("Follow Me");
        case FM::Manual:         return QStringLiteral("Manual");
        case FM::Altctl:         return QStringLiteral("AltHold");
        case FM::Posctl:         return QStringLiteral("PosHold");
        case FM::Acro:           return QStringLiteral("Acro");
        case FM::Stabilized:     return QStringLiteral("Stabilize");
        case FM::Rattitude:      return QStringLiteral("Rattitude");
        case FM::Unknown:
        default:                 return QStringLiteral("Unknown");
    }
}

QString gps_status_to_string(const mavsdk::Telemetry::GpsInfo &gps)
{
    using FT = mavsdk::Telemetry::FixType;
    switch (gps.fix_type) {
        case FT::NoGps:   return QStringLiteral("GPS: No GPS");
        case FT::NoFix:   return QStringLiteral("GPS: No Fix");
        case FT::Fix2D:   return QStringLiteral("GPS: 2D Fix (%1)").arg(gps.num_satellites);
        case FT::Fix3D:   return QStringLiteral("GPS: 3D Fix (%1)").arg(gps.num_satellites);
        case FT::FixDgps: return QStringLiteral("GPS: DGPS (%1)").arg(gps.num_satellites);
        case FT::RtkFloat:return QStringLiteral("GPS: RTK Float (%1)").arg(gps.num_satellites);
        case FT::RtkFixed:return QStringLiteral("GPS: RTK Fixed (%1)").arg(gps.num_satellites);
        default:          return QStringLiteral("GPS: Unknown");
    }
}

} // anonymous namespace

QString calculate_flight_time()
{
    auto &ctx = get_telem_context();
    if (ctx.isFlying) {
        auto now = std::chrono::steady_clock::now();
        ctx.elapsedFlightSecs = std::chrono::duration_cast<std::chrono::seconds>(now - ctx.flightStartTime).count();
        if (ctx.elapsedFlightSecs < 0)
            ctx.elapsedFlightSecs = 0;
    }

    int hours = static_cast<int>(ctx.elapsedFlightSecs / 3600);
    int mins = static_cast<int>((ctx.elapsedFlightSecs % 3600) / 60);
    int secs = static_cast<int>(ctx.elapsedFlightSecs % 60);

    QString formatted = QString::asprintf("%02d:%02d:%02d", hours, mins, secs);
    if (ctx.data.flightTime != formatted) {
        ctx.data.flightTime = formatted;
        update_hud_property("flightTime", ctx.data.flightTime);
    }
    return formatted;
}

void start_flight_timer()
{
    auto &ctx = get_telem_context();
    if (!ctx.isFlying) {
        ctx.isFlying = true;
        ctx.flightStartTime = std::chrono::steady_clock::now();
    }
    calculate_flight_time();
}

void stop_flight_timer()
{
    auto &ctx = get_telem_context();
    ctx.isFlying = false;
    calculate_flight_time();
}

void on_flight_timer_tick()
{
    calculate_flight_time();
}

void init_status_subscriptions(mavsdk::Telemetry &telem)
{
    // 1. Battery status
    telem.subscribe_battery([](mavsdk::Telemetry::Battery bat) {
        auto &ctx = get_telem_context();
        double voltage = std::isnan(bat.voltage_v) ? 0.0 : static_cast<double>(bat.voltage_v);
        int percent = 0;
        if (!std::isnan(bat.remaining_percent)) {
            if (bat.remaining_percent <= 1.0f && bat.remaining_percent > 0.0f)
                percent = std::clamp(static_cast<int>(std::round(bat.remaining_percent * 100.0f)), 0, 100);
            else
                percent = std::clamp(static_cast<int>(std::round(bat.remaining_percent)), 0, 100);
        }

        if (ctx.data.batteryVoltage != voltage) {
            ctx.data.batteryVoltage = voltage;
            update_hud_property("batteryVoltage", voltage);
        }

        if (ctx.data.batteryPercent != percent || ctx.data.topBatteryPercent != percent) {
            ctx.data.batteryPercent = percent;
            ctx.data.topBatteryPercent = percent;
            update_hud_property("batteryPercent", percent);
            update_hud_property("topBatteryPercent", percent);
        }
    });

    // 2. Flight Mode
    telem.subscribe_flight_mode([](mavsdk::Telemetry::FlightMode mode) {
        auto &ctx = get_telem_context();
        QString modeStr = flight_mode_to_string(mode);
        if (ctx.data.flightMode != modeStr) {
            ctx.data.flightMode = modeStr;
            update_hud_property("flightMode", modeStr);
        }
    });

    // 3. Armed State
    telem.subscribe_armed([](bool armed) {
        auto &ctx = get_telem_context();
        if (ctx.data.armed != armed) {
            ctx.data.armed = armed;
            update_hud_property("armed", armed);

            if (armed)
                start_flight_timer();
            else
                stop_flight_timer();
        }
    });

    // 4. In-Air State
    telem.subscribe_in_air([](bool in_air) {
        if (in_air)
            start_flight_timer();
    });

    // 5. GPS Info
    telem.subscribe_gps_info([](mavsdk::Telemetry::GpsInfo gps) {
        auto &ctx = get_telem_context();
        QString gpsStr = gps_status_to_string(gps);
        if (ctx.data.gpsStatus != gpsStr) {
            ctx.data.gpsStatus = gpsStr;
            update_hud_property("gpsStatus", gpsStr);
        }
    });
}
