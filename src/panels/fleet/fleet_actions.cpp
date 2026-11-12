#include <MavOps/fleet/fleet.hpp>
#include <MavOps/fleet/internal.hpp>
#include <MavOps/hud/telem.hpp>
#include <MavOps/map/geotag/geotag.hpp>
#include <QDebug>

using namespace mavsdk;

void select_active_drone(int droneId)
{
    auto &ctx = get_fleet_context();
    if (ctx.activeDroneId == droneId)
        return;

    qInfo() << "Switching active drone from" << ctx.activeDroneId << "to" << droneId;
    ctx.activeDroneId = droneId;
    sync_active_drone_all();

    if (ctx.window) {
        auto telem = getHudTelemetryData(droneId);
        int idx = drone_id_to_index(droneId);
        drawFleetDrone(ctx.window, droneId, ctx.droneSlots[idx].name, 0.0, 0.0, telem.heading, true);
    }
}

void arm_active_drone(bool arm)
{
    auto &ctx = get_fleet_context();
    int idx = drone_id_to_index(ctx.activeDroneId);
    auto &slot = ctx.droneSlots[idx];

    if (!slot.action) {
        qWarning() << "arm_active_drone: No action plugin for drone" << slot.name;
        return;
    }

    if (arm) {
        slot.action->arm_async([slotName = slot.name](Action::Result res) {
            if (res != Action::Result::Success)
                qWarning() << "Arming failed for" << slotName << "code:" << static_cast<int>(res);
        });
    } else {
        slot.action->disarm_async([slotName = slot.name](Action::Result res) {
            if (res != Action::Result::Success)
                qWarning() << "Disarming failed for" << slotName << "code:" << static_cast<int>(res);
        });
    }
}

void rtl_active_drone(bool rtl)
{
    auto &ctx = get_fleet_context();
    int idx = drone_id_to_index(ctx.activeDroneId);
    auto &slot = ctx.droneSlots[idx];

    if (!slot.action) {
        qWarning() << "rtl_active_drone: No action plugin for drone" << slot.name;
        return;
    }

    if (rtl) {
        slot.action->return_to_launch_async([slotName = slot.name](Action::Result res) {
            if (res != Action::Result::Success)
                qWarning() << "RTL command failed for" << slotName << "code:" << static_cast<int>(res);
        });
    }
}
