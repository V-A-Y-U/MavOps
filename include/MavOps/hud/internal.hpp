#pragma once

#include <MavOps/hud/telem.hpp>
#include <mavsdk/mavsdk.hpp>
#include <mavsdk/plugins/telemetry/telemetry.hpp>
#include <chrono>
#include <memory>
#include <QObject>
#include <QPointer>
#include <QString>
#include <QTimer>
#include <QVariant>

using namespace mavsdk;

struct TelemSlot {
    std::shared_ptr<System> system{nullptr};
    std::unique_ptr<Telemetry> telemetry{nullptr};
    HudTelemetryData data{};
    bool hasGpsHeading{false};
    bool isFlying{false};
    std::chrono::steady_clock::time_point flightStartTime{};
    int64_t elapsedFlightSecs{0};
    double latitude{0.0};
    double longitude{0.0};
    double heading{0.0};
    bool hasPosition{false};
};

struct TelemContext {
    TelemSlot telemSlots[5]{};
    int activeDroneId{1};
    QPointer<QObject> hudTarget{nullptr};
    QPointer<QObject> window{nullptr};
    QTimer *flightTimer{nullptr};
};

TelemContext &get_telem_context();
TelemSlot &get_telem_slot(int droneId);

QObject *find_hud_panel(QObject *root);
void update_hud_property(const char *name, const QVariant &value);
void sync_hud_all_properties();

void init_attitude_subscriptions(Telemetry &telem, int droneId);
void init_motion_subscriptions(Telemetry &telem, int droneId);
void init_status_subscriptions(Telemetry &telem, int droneId);
void request_native_rates(Telemetry &telem);
void on_flight_timer_tick();
