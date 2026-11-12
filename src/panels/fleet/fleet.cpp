#include <MavOps/fleet/fleet.hpp>
#include <MavOps/fleet/internal.hpp>
#include <MavOps/hud/telem.hpp>
#include <MavOps/params/params.hpp>
#include <MavOps/flog/flog.hpp>
#include <QDateTime>
#include <QVariant>

using namespace mavsdk;

bool init_fleet_manager(QObject *window)
{
    if (!window)
        return false;

    auto &ctx = get_fleet_context();
    if (ctx.initialized)
        return true;
    ctx.initialized = true;

    ctx.window = window;
    ctx.channelTarget = find_channel_panel(window);

    for (int i = 0; i < DRONE_COUNT; ++i) {
        auto &slot = ctx.droneSlots[i];
        slot.id = kDroneConfigs[i].id;
        slot.name = QString::fromLatin1(kDroneConfigs[i].name);
        slot.port = kDroneConfigs[i].port;
        slot.isConnected = false;
        slot.isArmed = false;
        slot.isRtl = false;

        attachHudTelemetry(window, nullptr, slot.id);
        attachSubDisplayParams(window, nullptr, slot.id);
        attachSubDisplayFlog(window, nullptr, slot.id);
    }

    if (!ctx.pollTimer) {
        ctx.pollTimer = new QTimer(window);
        QObject::connect(ctx.pollTimer, &QTimer::timeout, window, []() {
            auto &ctx = get_fleet_context();
            if (!ctx.channelTarget)
                return;

            QObject *panel = ctx.channelTarget.data();
            int qmlDrone = panel->property("selectedDroneIndex").toInt();
            if (qmlDrone >= 1 && qmlDrone <= DRONE_COUNT && qmlDrone != ctx.activeDroneId)
                select_active_drone(qmlDrone);

            int activeIdx = drone_id_to_index(ctx.activeDroneId);
            auto &slot = ctx.droneSlots[activeIdx];

            bool qmlArmed = panel->property("isArmed").toBool();
            bool effectiveArmed = slot.isArmed || slot.isArmPending;
            if (qmlArmed != effectiveArmed) {
                if (slot.isConnected) {
                    if (qmlArmed) {
                        slot.isArmPending = true;
                        slot.armRequestTimeMs = QDateTime::currentMSecsSinceEpoch();
                        arm_active_drone(true);
                    } else {
                        slot.isArmPending = false;
                        slot.isArmed = false;
                        arm_active_drone(false);
                    }
                } else {
                    slot.isArmed = false;
                    slot.isArmPending = false;
                    panel->setProperty("isArmed", false);
                }
            }

            if (slot.isArmPending) {
                if (slot.isArmed) {
                    slot.isArmPending = false;
                } else if (QDateTime::currentMSecsSinceEpoch() - slot.armRequestTimeMs >= 1000) {
                    slot.isArmPending = false;
                    slot.isArmed = false;
                    panel->setProperty("isArmed", false);
                }
            }

            bool qmlRtl = panel->property("isRtl").toBool();
            if (qmlRtl != slot.isRtl) {
                if (slot.isConnected) {
                    rtl_active_drone(qmlRtl);
                    slot.isRtl = qmlRtl;
                } else {
                    slot.isRtl = false;
                    panel->setProperty("isRtl", false);
                }
            }

            sync_active_drone_annunciators();
        });
        ctx.pollTimer->start(33);
    }

    for (int i = 0; i < DRONE_COUNT; ++i)
        start_slot_listener(i);

    sync_active_drone_all();
    return true;
}

void stop_fleet_manager()
{
    auto &ctx = get_fleet_context();
    if (ctx.pollTimer) {
        ctx.pollTimer->stop();
        ctx.pollTimer->deleteLater();
        ctx.pollTimer = nullptr;
    }

    detachAllHudTelemetry();
    detachAllSubDisplayParams();
    detachAllSubDisplayFlog();

    for (int i = 0; i < DRONE_COUNT; ++i) {
        auto &slot = ctx.droneSlots[i];
        slot.action.reset();
        slot.system.reset();
        slot.mavsdkInstance.reset();
    }

    ctx.initialized = false;
}
