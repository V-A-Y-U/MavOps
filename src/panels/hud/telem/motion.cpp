#include "telem_internal.hpp"

#include <cmath>

void init_motion_subscriptions(mavsdk::Telemetry &telem)
{
    // 1. Velocity NED (Groundspeed)
    telem.subscribe_velocity_ned([](mavsdk::Telemetry::VelocityNed vel) {
        if (std::isnan(vel.north_m_s) || std::isnan(vel.east_m_s))
            return;

        auto &ctx = get_telem_context();
        double gs = std::hypot(static_cast<double>(vel.north_m_s), static_cast<double>(vel.east_m_s));
        if (ctx.data.groundspeed != gs) {
            ctx.data.groundspeed = gs;
            update_hud_property("groundspeed", gs);
        }
    });

    // 2. Fixed-wing Metrics: Indicated Airspeed and Groundspeed
    telem.subscribe_fixedwing_metrics([](mavsdk::Telemetry::FixedwingMetrics metrics) {
        auto &ctx = get_telem_context();

        if (!std::isnan(metrics.airspeed_m_s) && metrics.airspeed_m_s >= 0.0f) {
            double as = static_cast<double>(metrics.airspeed_m_s);
            if (ctx.data.airspeed != as) {
                ctx.data.airspeed = as;
                update_hud_property("airspeed", as);
            }
        }

        if (!std::isnan(metrics.groundspeed_m_s) && metrics.groundspeed_m_s >= 0.0f) {
            double gs = static_cast<double>(metrics.groundspeed_m_s);
            if (ctx.data.groundspeed != gs) {
                ctx.data.groundspeed = gs;
                update_hud_property("groundspeed", gs);
            }
        }
    });

    // 3. Altitude: Relative altitude
    telem.subscribe_altitude([](mavsdk::Telemetry::Altitude alt) {
        float relAlt = alt.altitude_relative_m;
        if (std::isnan(relAlt))
            relAlt = alt.altitude_amsl_m;

        if (std::isnan(relAlt))
            return;

        auto &ctx = get_telem_context();
        double a = static_cast<double>(relAlt);
        if (ctx.data.altitude != a) {
            ctx.data.altitude = a;
            update_hud_property("altitude", a);
        }
    });

    // 4. Position fallback for altitude
    telem.subscribe_position([](mavsdk::Telemetry::Position pos) {
        float relAlt = pos.relative_altitude_m;
        if (std::isnan(relAlt))
            relAlt = pos.absolute_altitude_m;

        if (std::isnan(relAlt))
            return;

        auto &ctx = get_telem_context();
        double a = static_cast<double>(relAlt);
        if (ctx.data.altitude == 0.0 && a != 0.0) {
            ctx.data.altitude = a;
            update_hud_property("altitude", a);
        }
    });
}
