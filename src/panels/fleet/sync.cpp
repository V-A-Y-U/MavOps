#include <MavOps/fleet/fleet.hpp>
#include <MavOps/fleet/internal.hpp>
#include <MavOps/hud/telem.hpp>
#include <MavOps/params/params.hpp>
#include <MavOps/flog/flog.hpp>
#include <MavOps/waypt/waypt.hpp>

using namespace mavsdk;

void sync_active_drone_all()
{
    int activeId = get_active_drone_id();
    selectHudDrone(activeId);
    selectParamsDrone(activeId);
    selectFlogDrone(activeId);
    selectWayptDrone(activeId);
    sync_active_drone_annunciators();
}
