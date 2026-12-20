#include <MavOps/fleet/fleet.hpp>
#include <MavOps/fleet/internal.hpp>
#include <MavOps/hud/telem.hpp>
#include <MavOps/params/params.hpp>
#include <MavOps/flog/flog.hpp>
#include <MavOps/waypt/waypt.hpp>
#include <QDebug>
#include <QTime>
#include <iostream>
#include <qstringliteral.h>
#include <thread>

using namespace mavsdk;

void start_slot_listener(int slotIdx)
{
    if (slotIdx < 0 || slotIdx >= DRONE_COUNT)
        return;

    auto &ctx = get_fleet_context();
    auto &slot = ctx.droneSlots[slotIdx];

    slot.mavsdkInstance = std::make_unique<Mavsdk>(
        Mavsdk::Configuration{static_cast<uint32_t>(240 + slotIdx), 190, false});
    QString connUrl = QStringLiteral("udpin://0.0.0.0:%1").arg(slot.port);

    if (slotIdx == 0) connUrl = QStringLiteral(DRISHTI_CONNECTION_URL);
    if (slotIdx == 1) connUrl = QStringLiteral(RAKSHAK_CONNECTION_URL);

    ConnectionResult res = slot.mavsdkInstance->add_any_connection(connUrl.toStdString());
    if (res != ConnectionResult::Success) {
        qWarning() << "Slot" << slotIdx << "(" << slot.name << ") failed to bind to" << connUrl
                   << "error code:" << static_cast<int>(res);
        return;
    }

    qInfo().noquote() << "Slot" << slotIdx << "(" << slot.name << ") listening on" << connUrl;

    slot.mavsdkInstance->subscribe_on_new_system([slotIdx]() {
        auto &ctx = get_fleet_context();
        auto &slot = ctx.droneSlots[slotIdx];
        if (slot.system)
            return;

        auto systems = slot.mavsdkInstance->systems();
        if (systems.empty())
            return;

        std::shared_ptr<System> targetSystem = nullptr;
        for (auto &sys : systems) {
            if (sys->get_system_id() == static_cast<uint8_t>(slot.id)) {
                targetSystem = sys;
                break;
            }
        }
        if (!targetSystem)
            targetSystem = systems.front();

        slot.system = targetSystem;
        slot.isConnected = true;
        slot.action = std::make_unique<Action>(slot.system);

        qInfo().noquote() << "Drone connected in slot" << slotIdx << ":" << slot.name
                          << "sysid:" << slot.system->get_system_id();

        if (ctx.window) {
            attachHudTelemetry(ctx.window, slot.system, slot.id);
            attachSubDisplayParams(ctx.window, slot.system, slot.id);
            attachSubDisplayFlog(ctx.window, slot.system, slot.id);
            attachSubDisplayWaypt(ctx.window, slot.system, slot.id);
        }

        slot.system->subscribe_is_connected([slotIdx](bool connected) {
            auto &ctx = get_fleet_context();
            auto &slot = ctx.droneSlots[slotIdx];
            slot.isConnected = connected;
            qInfo().noquote() << "Drone" << slot.name << "connection state:" << connected;

            QString timeStr = QTime::currentTime().toString(QStringLiteral("hh:mm:ss"));
            if (!connected) {
                resetFlog(slot.id);
                setParamsDroneConnected(slot.id, false);
                setWayptDroneConnected(slot.id, false);
            } else {
                QString msg = QStringLiteral("[%1|%2] Connection state: Connected").arg(timeStr, slot.name);
                appendFlogMessage(slot.id, msg);
                setParamsDroneConnected(slot.id, true);
                setWayptDroneConnected(slot.id, true);
            }

            sync_active_drone_annunciators();
        });

        if (slot.id == ctx.activeDroneId)
            sync_active_drone_all();
        else
            sync_active_drone_annunciators();
    });
}
