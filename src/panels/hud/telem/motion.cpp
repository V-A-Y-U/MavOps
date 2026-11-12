#include <MavOps/hud/internal.hpp>
#include <MavOps/map/geotag/geotag.hpp>
#include <cmath>

using namespace mavsdk;

void init_motion_subscriptions(Telemetry &telem, int droneId)
{
    telem.subscribe_velocity_ned([droneId](Telemetry::VelocityNed vel) {
        if (std::isnan(vel.north_m_s) || std::isnan(vel.east_m_s))
            return;

        auto &slot = get_telem_slot(droneId);
        double gs = std::hypot(static_cast<double>(vel.north_m_s), static_cast<double>(vel.east_m_s));
        slot.data.groundspeed = gs;

        if (droneId == get_active_hud_drone_id())
            update_hud_property("groundspeed", gs);
    });

    telem.subscribe_fixedwing_metrics([droneId](Telemetry::FixedwingMetrics metrics) {
        auto &slot = get_telem_slot(droneId);

        if (!std::isnan(metrics.airspeed_m_s) && metrics.airspeed_m_s >= 0.0f) {
            double as = static_cast<double>(metrics.airspeed_m_s);
            slot.data.airspeed = as;
            if (droneId == get_active_hud_drone_id())
                update_hud_property("airspeed", as);
        }

        if (!std::isnan(metrics.groundspeed_m_s) && metrics.groundspeed_m_s >= 0.0f) {
            double gs = static_cast<double>(metrics.groundspeed_m_s);
            slot.data.groundspeed = gs;
            if (droneId == get_active_hud_drone_id())
                update_hud_property("groundspeed", gs);
        }
    });

    telem.subscribe_altitude([droneId](Telemetry::Altitude alt) {
        float relAlt = alt.altitude_relative_m;
        if (std::isnan(relAlt))
            relAlt = alt.altitude_amsl_m;
        if (std::isnan(relAlt))
            return;

        auto &slot = get_telem_slot(droneId);
        double a = static_cast<double>(relAlt);
        slot.data.altitude = a;

        if (droneId == get_active_hud_drone_id())
            update_hud_property("altitude", a);
    });

    telem.subscribe_position([droneId](Telemetry::Position pos) {
        auto &slot = get_telem_slot(droneId);
        auto &ctx = get_telem_context();

        if (!std::isnan(pos.latitude_deg) && !std::isnan(pos.longitude_deg)) {
            slot.latitude = pos.latitude_deg;
            slot.longitude = pos.longitude_deg;
            slot.hasPosition = true;
            if (ctx.window) {
                QString name = QStringLiteral("Drone %1").arg(droneId);
                drawFleetDrone(ctx.window, droneId, name, slot.latitude, slot.longitude, slot.heading, droneId == ctx.activeDroneId);
            }
        }

        float relAlt = std::isnan(pos.relative_altitude_m) ? pos.absolute_altitude_m : pos.relative_altitude_m;
        if (!std::isnan(relAlt)) {
            double a = static_cast<double>(relAlt);
            if (slot.data.altitude == 0.0 && a != 0.0) {
                slot.data.altitude = a;
                if (droneId == get_active_hud_drone_id())
                    update_hud_property("altitude", a);
            }
        }
    });
}
