#pragma once

#include <memory>
#include <QString>

class QObject;

namespace mavsdk {
class System;
class Telemetry;
}

// Telemetry snapshot data struct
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

// Main entry point: attaches MAVLink telemetry to the HUDPanel inside window
bool attachHudTelemetry(QObject *window, std::shared_ptr<mavsdk::System> system);

// Disconnects and stops telemetry subscriptions
void detachHudTelemetry();

// Returns the latest telemetry data snapshot
HudTelemetryData getHudTelemetryData();

// Calculates and returns the current flight duration formatted as HH:mm:ss
QString calculateFlightTime();

// Sets target altitude on HUD
void setHudTargetAltitude(double alt);
