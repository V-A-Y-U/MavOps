#pragma once

#include <MavOps/fleet/fleet.hpp>
#include <QObject>
#include <QString>

using namespace mavsdk;

#define DRISHTI_CONNECTION_URL "udpin://0.0.0.0:14540"
#define RAKSHAK_CONNECTION_URL "serial:/dev/ttyACM0:57600"

struct DroneConfig {
    int id;
    const char *name;
    uint16_t port;
};

extern const DroneConfig kDroneConfigs[DRONE_COUNT];

void start_slot_listener(int slotIdx);
