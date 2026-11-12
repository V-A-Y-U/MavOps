#include <MavOps/hud/internal.hpp>
#include <cmath>
#include <numbers>

using namespace mavsdk;

void init_attitude_subscriptions(Telemetry &telem, int droneId)
{
    telem.subscribe_attitude_euler([droneId](Telemetry::EulerAngle euler) {
        if (std::isnan(euler.roll_deg) || std::isnan(euler.pitch_deg))
            return;

        auto &slot = get_telem_slot(droneId);
        double roll = static_cast<double>(euler.roll_deg);
        double pitch = static_cast<double>(euler.pitch_deg);
        slot.data.roll = roll;
        slot.data.pitch = pitch;

        if (!slot.hasGpsHeading && !std::isnan(euler.yaw_deg)) {
            double hdg = std::fmod(std::fmod(static_cast<double>(euler.yaw_deg), 360.0) + 360.0, 360.0);
            slot.data.heading = hdg;
            slot.heading = hdg;
            if (droneId == get_active_hud_drone_id())
                update_hud_property("heading", hdg);
        }

        if (droneId == get_active_hud_drone_id()) {
            update_hud_property("roll", roll);
            update_hud_property("pitch", pitch);
        }
    });

    telem.subscribe_heading([droneId](Telemetry::Heading heading) {
        if (std::isnan(heading.heading_deg))
            return;

        auto &slot = get_telem_slot(droneId);
        slot.hasGpsHeading = true;
        double hdg = std::fmod(std::fmod(static_cast<double>(heading.heading_deg), 360.0) + 360.0, 360.0);
        slot.data.heading = hdg;
        slot.heading = hdg;

        if (droneId == get_active_hud_drone_id())
            update_hud_property("heading", hdg);
    });

    telem.subscribe_attitude_angular_velocity_body([droneId](Telemetry::AngularVelocityBody rates) {
        if (std::isnan(rates.yaw_rad_s))
            return;

        auto &slot = get_telem_slot(droneId);
        double yawRate = static_cast<double>(rates.yaw_rad_s) * (180.0 / std::numbers::pi);
        slot.data.turnRate = yawRate;

        if (droneId == get_active_hud_drone_id())
            update_hud_property("turnRate", yawRate);
    });
}
