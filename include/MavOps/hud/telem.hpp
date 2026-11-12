#pragma once

#include <memory>
#include <QObject>
#include <QString>
#include <mavsdk.hpp>

using namespace mavsdk;

struct HudTelemetryData {
    double roll{0.0};
    double pitch{0.0};
    double heading{304.0};
    double airspeed{0.0};
    double groundspeed{0.0};
    double altitude{0.0};
    double targetAltitude{0.0};
    double batteryVoltage{10.0};
    int batteryPercent{10};
    int topBatteryPercent{22};
    bool armed{false};
    QString flightMode{QStringLiteral("Stabilize")};
    QString gpsStatus{QStringLiteral("GPS: No Fix")};
    QString flightTime{QStringLiteral("00:00:00")};
    double turnRate{0.0};
};

bool attachHudTelemetry(QObject *window, std::shared_ptr<System> system, int droneId);
void detachHudTelemetry(int droneId);
void detachAllHudTelemetry();
void selectHudDrone(int droneId);
int get_active_hud_drone_id();
HudTelemetryData getHudTelemetryData(int droneId);
QString calculateFlightTime(int droneId);
void setHudTargetAltitude(double alt);
void sync_telem_graph_history(int droneId);
