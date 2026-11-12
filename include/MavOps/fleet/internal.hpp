#pragma once

#include <MavOps/fleet/fleet.hpp>
#include <QObject>
#include <QString>

using namespace mavsdk;

struct DroneConfig {
    int id;
    const char *name;
    uint16_t port;
};

extern const DroneConfig kDroneConfigs[DRONE_COUNT];

void start_slot_listener(int slotIdx);
