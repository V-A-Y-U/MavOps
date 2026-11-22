#include <MavOps/hud/internal.hpp>
#include <MavOps/map/geotag/geotag.hpp>
#include <cmath>

using namespace mavsdk;

static double calculateDistanceMeters(double lat1, double lon1, double lat2, double lon2)
{
    constexpr double kPi = 3.14159265358979323846;
    constexpr double R = 6371000.0;
    const double dLat = (lat2 - lat1) * (kPi / 180.0);
    const double dLon = (lon2 - lon1) * (kPi / 180.0);
    const double rlat1 = lat1 * (kPi / 180.0);
    const double rlat2 = lat2 * (kPi / 180.0);

    const double a = std::sin(dLat / 2.0) * std::sin(dLat / 2.0) +
                     std::cos(rlat1) * std::cos(rlat2) *
                     std::sin(dLon / 2.0) * std::sin(dLon / 2.0);
    const double c = 2.0 * std::atan2(std::sqrt(a), std::sqrt(1.0 - a));
    return R * c;
}

void init_motion_subscriptions(Telemetry &telem, int droneId)
{
    telem.subscribe_home([droneId](Telemetry::HomePosition home) {
        if (std::isnan(home.latitude_deg) || std::isnan(home.longitude_deg))
            return;
        if (std::abs(home.latitude_deg) < 1e-6 && std::abs(home.longitude_deg) < 1e-6)
            return;

        auto &slot = get_telem_slot(droneId);
        slot.homeLatitude = home.latitude_deg;
        slot.homeLongitude = home.longitude_deg;
        slot.hasHomePosition = true;
        setDroneHome(droneId, home.latitude_deg, home.longitude_deg);

        if (slot.hasPosition) {
            slot.homeDistance = calculateDistanceMeters(slot.homeLatitude, slot.homeLongitude,
                                                       slot.latitude, slot.longitude);
            if (droneId == get_active_hud_drone_id())
                update_hud_property("homeDistance", slot.homeDistance);
        }
    });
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

            if (!slot.hasHomePosition && (std::abs(pos.latitude_deg) > 1e-6 || std::abs(pos.longitude_deg) > 1e-6)) {
                slot.homeLatitude = pos.latitude_deg;
                slot.homeLongitude = pos.longitude_deg;
                slot.hasHomePosition = true;
                setDroneHome(droneId, pos.latitude_deg, pos.longitude_deg);
            }

            if (slot.hasHomePosition) {
                slot.homeDistance = calculateDistanceMeters(slot.homeLatitude, slot.homeLongitude,
                                                           slot.latitude, slot.longitude);
            }

            if (droneId == get_active_hud_drone_id()) {
                update_hud_property("latitude", pos.latitude_deg);
                update_hud_property("longitude", pos.longitude_deg);
                update_hud_property("homeDistance", slot.homeDistance);
            }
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
