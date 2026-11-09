#include "telem_internal.hpp"

#include <cmath>
#include <numbers>

void init_attitude_subscriptions(mavsdk::Telemetry &telem)
{
    // 1. Attitude Euler (Roll, Pitch, Yaw) at native frequency
    telem.subscribe_attitude_euler([](mavsdk::Telemetry::EulerAngle euler) {
        if (std::isnan(euler.roll_deg) || std::isnan(euler.pitch_deg))
            return;

        auto &ctx = get_telem_context();
        double roll = static_cast<double>(euler.roll_deg);
        double pitch = static_cast<double>(euler.pitch_deg);

        if (ctx.data.roll != roll) {
            ctx.data.roll = roll;
            update_hud_property("roll", roll);
        }

        if (ctx.data.pitch != pitch) {
            ctx.data.pitch = pitch;
            update_hud_property("pitch", pitch);
        }

        if (!ctx.hasGpsHeading && !std::isnan(euler.yaw_deg)) {
            double hdg = std::fmod(std::fmod(static_cast<double>(euler.yaw_deg), 360.0) + 360.0, 360.0);
            if (ctx.data.heading != hdg) {
                ctx.data.heading = hdg;
                update_hud_property("heading", hdg);
            }
        }
    });

    // 2. Heading from compass / GPS
    telem.subscribe_heading([](mavsdk::Telemetry::Heading heading) {
        if (std::isnan(heading.heading_deg))
            return;

        auto &ctx = get_telem_context();
        ctx.hasGpsHeading = true;
        double hdg = std::fmod(std::fmod(static_cast<double>(heading.heading_deg), 360.0) + 360.0, 360.0);
        if (ctx.data.heading != hdg) {
            ctx.data.heading = hdg;
            update_hud_property("heading", hdg);
        }
    });

    // 3. Angular velocity: turn rate / yaw rate (deg/s)
    telem.subscribe_attitude_angular_velocity_body([](mavsdk::Telemetry::AngularVelocityBody rates) {
        if (std::isnan(rates.yaw_rad_s))
            return;

        auto &ctx = get_telem_context();
        double yawRate = static_cast<double>(rates.yaw_rad_s) * (180.0 / std::numbers::pi);
        if (ctx.data.turnRate != yawRate) {
            ctx.data.turnRate = yawRate;
            update_hud_property("turnRate", yawRate);
        }
    });
}
