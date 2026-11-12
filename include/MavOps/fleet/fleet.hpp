#pragma once

#include <mavsdk.hpp>
#include <mavsdk/plugins/action/action.hpp>
#include <memory>
#include <QObject>
#include <QPointer>
#include <QString>
#include <QTimer>

using namespace mavsdk;

enum DroneIndex {
    DRONE_DRISHTI = 1,
    DRONE_RAKSHAK = 2,
    DRONE_SAGAR   = 3,
    DRONE_JATAYU  = 4,
    DRONE_GARUD   = 5,
    DRONE_COUNT   = 5
};

struct DroneSlot {
    int id{1};
    QString name{};
    uint16_t port{14540};

    std::unique_ptr<Mavsdk> mavsdkInstance{nullptr};
    std::shared_ptr<System> system{nullptr};
    std::unique_ptr<Action> action{nullptr};

    bool isConnected{false};
    bool isArmed{false};
    bool isRtl{false};
    bool isArmPending{false};
    int64_t armRequestTimeMs{0};
};

struct FleetContext {
    DroneSlot droneSlots[DRONE_COUNT]{};
    int activeDroneId{DRONE_DRISHTI};

    QPointer<QObject> window{nullptr};
    QPointer<QObject> channelTarget{nullptr};
    QTimer *pollTimer{nullptr};
    bool initialized{false};
};

FleetContext &get_fleet_context();

bool init_fleet_manager(QObject *window);
void stop_fleet_manager();

void select_active_drone(int droneId);
void arm_active_drone(bool arm);
void rtl_active_drone(bool rtl);

int get_active_drone_id();
int drone_id_to_index(int droneId);

void sync_active_drone_all();
void sync_active_drone_annunciators();

QObject *find_channel_panel(QObject *root);
