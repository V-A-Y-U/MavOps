#include <MavOps/hud/internal.hpp>
#include <MavOps/flog/flog.hpp>
#include <MavOps/fleet/fleet.hpp>
#include <MavOps/fleet/internal.hpp>
#include <algorithm>
#include <cmath>
#include <QDebug>
#include <QTime>

using namespace mavsdk;

static QString flight_mode_to_string(Telemetry::FlightMode mode)
{
    using FM = Telemetry::FlightMode;
    switch (mode) {
        case FM::Ready: return QStringLiteral("Ready");
        case FM::Takeoff: return QStringLiteral("Takeoff");
        case FM::Hold: return QStringLiteral("Hold");
        case FM::Mission: return QStringLiteral("Mission");
        case FM::ReturnToLaunch: return QStringLiteral("RTL");
        case FM::Land: return QStringLiteral("Land");
        case FM::Offboard: return QStringLiteral("Offboard");
        case FM::FollowMe: return QStringLiteral("Follow Me");
        case FM::Manual: return QStringLiteral("Manual");
        case FM::Altctl: return QStringLiteral("AltHold");
        case FM::Posctl: return QStringLiteral("PosHold");
        case FM::Acro: return QStringLiteral("Acro");
        case FM::Stabilized: return QStringLiteral("Stabilize");
        case FM::Rattitude: return QStringLiteral("Rattitude");
        default: return QStringLiteral("Unknown");
    }
}

static QString gps_status_to_string(const Telemetry::GpsInfo &gps)
{
    using FT = Telemetry::FixType;
    switch (gps.fix_type) {
        case FT::NoGps: return QStringLiteral("GPS: No GPS");
        case FT::NoFix: return QStringLiteral("GPS: No Fix");
        case FT::Fix2D: return QStringLiteral("GPS: 2D Fix (%1)").arg(gps.num_satellites);
        case FT::Fix3D: return QStringLiteral("GPS: 3D Fix (%1)").arg(gps.num_satellites);
        case FT::FixDgps: return QStringLiteral("GPS: DGPS (%1)").arg(gps.num_satellites);
        case FT::RtkFloat: return QStringLiteral("GPS: RTK Float (%1)").arg(gps.num_satellites);
        case FT::RtkFixed: return QStringLiteral("GPS: RTK Fixed (%1)").arg(gps.num_satellites);
        default: return QStringLiteral("GPS: Unknown");
    }
}

QString calculateFlightTime(int droneId)
{
    auto &slot = get_telem_slot(droneId);
    if (slot.isFlying) {
        auto now = std::chrono::steady_clock::now();
        slot.elapsedFlightSecs = std::chrono::duration_cast<std::chrono::seconds>(now - slot.flightStartTime).count();
        if (slot.elapsedFlightSecs < 0)
            slot.elapsedFlightSecs = 0;
    }

    int h = static_cast<int>(slot.elapsedFlightSecs / 3600);
    int m = static_cast<int>((slot.elapsedFlightSecs % 3600) / 60);
    int s = static_cast<int>(slot.elapsedFlightSecs % 60);
    slot.data.flightTime = QString::asprintf("%02d:%02d:%02d", h, m, s);
    if (droneId == get_active_hud_drone_id())
        update_hud_property("flightTime", slot.data.flightTime);
    return slot.data.flightTime;
}

void on_flight_timer_tick()
{
    for (int i = 1; i <= 5; ++i)
        calculateFlightTime(i);
}

void init_status_subscriptions(Telemetry &telem, int droneId)
{
    telem.subscribe_status_text([droneId](Telemetry::StatusText status_text) {
        QString timeStr = QTime::currentTime().toString(QStringLiteral("hh:mm:ss"));
        QString msg = QStringLiteral("[%1|MAVLink] %2").arg(timeStr, QString::fromStdString(status_text.text));
        appendFlogMessage(droneId, msg);
    });

    telem.subscribe_battery([droneId](Telemetry::Battery bat) {
        auto &slot = get_telem_slot(droneId);
        double voltage = std::isnan(bat.voltage_v) ? 0.0 : static_cast<double>(bat.voltage_v);
        int percent = 0;
        if (!std::isnan(bat.remaining_percent)) {
            float p = bat.remaining_percent;
            percent = (p <= 1.0f && p > 0.0f) ? std::clamp(static_cast<int>(std::round(p * 100.0f)), 0, 100)
                                              : std::clamp(static_cast<int>(std::round(p)), 0, 100);
        }
        slot.data.batteryVoltage = voltage; slot.data.batteryPercent = percent;
        if (droneId == get_active_hud_drone_id()) {
            update_hud_property("batteryVoltage", voltage);
            update_hud_property("batteryPercent", percent);
            sync_active_drone_annunciators();
        }
    });

    telem.subscribe_flight_mode([droneId](Telemetry::FlightMode mode) {
        auto &slot = get_telem_slot(droneId);
        slot.data.flightMode = flight_mode_to_string(mode);
        if (droneId == get_active_hud_drone_id())
            update_hud_property("flightMode", slot.data.flightMode);

        auto &fctx = get_fleet_context();
        int idx = drone_id_to_index(droneId);
        bool isRtl = (mode == Telemetry::FlightMode::ReturnToLaunch);
        if (fctx.droneSlots[idx].isRtl != isRtl) {
            fctx.droneSlots[idx].isRtl = isRtl;
            if (droneId == fctx.activeDroneId)
                sync_active_drone_annunciators();
        }
    });

    telem.subscribe_gps_info([droneId](Telemetry::GpsInfo gps) {
        auto &slot = get_telem_slot(droneId);
        slot.data.gpsStatus = gps_status_to_string(gps);
        if (droneId == get_active_hud_drone_id()) {
            update_hud_property("gpsStatus", slot.data.gpsStatus);
            sync_active_drone_annunciators();
        }
    });

    telem.subscribe_armed([droneId](bool armed) {
        auto &slot = get_telem_slot(droneId);
        slot.data.armed = armed;
        if (droneId == get_active_hud_drone_id())
            update_hud_property("armed", armed);

        auto &fctx = get_fleet_context();
        int idx = drone_id_to_index(droneId);
        if (fctx.droneSlots[idx].isArmed != armed) {
            fctx.droneSlots[idx].isArmed = armed;
            if (droneId == fctx.activeDroneId)
                sync_active_drone_annunciators();
        }
    });

    telem.subscribe_in_air([droneId](bool inAir) {
        auto &slot = get_telem_slot(droneId);
        if (inAir && !slot.isFlying) {
            slot.isFlying = true;
            slot.flightStartTime = std::chrono::steady_clock::now();
        } else if (!inAir && slot.isFlying) {
            slot.isFlying = false;
        }
    });
}
