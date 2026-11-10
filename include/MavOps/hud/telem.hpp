#pragma once

#include <memory>
#include <QString>
#include <mavsdk.hpp>

class QObject;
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

bool attachHudTelemetry(QObject *window, std::shared_ptr<System> system);
void detachHudTelemetry();
HudTelemetryData getHudTelemetryData();

QString calculateFlightTime();
void setHudTargetAltitude(double alt);
