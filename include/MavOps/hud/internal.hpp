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

struct TelemContext {
    std::shared_ptr<System> system{nullptr};
    std::unique_ptr<Telemetry> telemetry{nullptr};
    QPointer<QObject> hudTarget{nullptr};
    QTimer *flightTimer{nullptr};

    HudTelemetryData data{};

    bool hasGpsHeading{false};
    bool isFlying{false};
    std::chrono::steady_clock::time_point flightStartTime{};
    int64_t elapsedFlightSecs{0};
};

TelemContext &get_telem_context();

QString calculate_flight_time();

QObject *find_hud_panel(QObject *root);
void update_hud_property(const char *name, const QVariant &value);
void sync_hud_all_properties();

void init_attitude_subscriptions(Telemetry &telem);
void init_motion_subscriptions(Telemetry &telem);
void init_status_subscriptions(Telemetry &telem);
void request_native_rates(Telemetry &telem);

void start_flight_timer();
void stop_flight_timer();
void on_flight_timer_tick();
