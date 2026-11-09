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

struct TelemContext {
    std::shared_ptr<mavsdk::System> system{nullptr};
    std::unique_ptr<mavsdk::Telemetry> telemetry{nullptr};
    QPointer<QObject> hudTarget{nullptr};
    QTimer *flightTimer{nullptr};

    HudTelemetryData data{};

    bool hasGpsHeading{false};
    bool isFlying{false};
    std::chrono::steady_clock::time_point flightStartTime{};
    int64_t elapsedFlightSecs{0};
};

// Global context accessor (C-style singleton)
TelemContext &get_telem_context();

// Flight time calculator (status.cpp)
QString calculate_flight_time();

// HUD updater functions (hud_updater.cpp)
QObject *find_hud_panel(QObject *root);
void update_hud_property(const char *name, const QVariant &value);
void sync_hud_all_properties();

// Subscriptions (attitude.cpp, motion.cpp, status.cpp)
void init_attitude_subscriptions(mavsdk::Telemetry &telem);
void init_motion_subscriptions(mavsdk::Telemetry &telem);
void init_status_subscriptions(mavsdk::Telemetry &telem);
void request_native_rates(mavsdk::Telemetry &telem);

// Flight timer helper (status.cpp)
void start_flight_timer();
void stop_flight_timer();
void on_flight_timer_tick();
