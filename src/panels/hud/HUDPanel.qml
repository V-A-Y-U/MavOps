// Mission Planner style Flight HUD (Head-Up Display) / Primary Flight Display (PFD)
import QtQuick

Rectangle {
    id: root
    objectName: "hudPanel"

    // Flight Telemetry Properties (public API for bindings)
    property real roll: 0.0
    property real pitch: 0.0
    property real heading: 304.0
    property real airspeed: 0.0
    property real groundspeed: 0.0
    property real altitude: 0.0
    property real targetAltitude: 0.0
    property real batteryVoltage: 10.00
    property int batteryPercent: 10
    property int topBatteryPercent: 22
    property bool armed: false
    property string flightMode: "Stabilize"
    property string gpsStatus: "GPS: No Fix"
    property string flightTime: "03:15:31"
    property real turnRate: 0.0

    color: "#000000"
    border.width: 1
    border.color: "#2E2E2E"
    radius: 0
    clip: true

    // 1. Artificial Horizon (Sky, Ground, Horizon line, and Pitch ladder)
    HorizonDisplay {
        id: horizon
        anchors.fill: parent
        roll: root.roll
        pitch: root.pitch
    }

    // 2. Roll Arc, Bank Angle Pointer, and Aircraft Boresight Symbol
    RollPitchOverlay {
        id: rollPitchOverlay
        anchors.fill: parent
        roll: root.roll
    }

    // 3. Top Heading Tape, Digital Readout, and Turn Rate Bar
    HeadingTape {
        id: headingTape
        anchors.fill: parent
        heading: root.heading
        turnRate: root.turnRate
    }

    // 4. Airspeed & Altitude Tapes with Telemetry Readouts
    SpeedAltitudeTapes {
        id: speedAltitudeTapes
        anchors.fill: parent
        airspeed: root.airspeed
        groundspeed: root.groundspeed
        altitude: root.altitude
        targetAltitude: root.targetAltitude
        batteryVoltage: root.batteryVoltage
        batteryPercent: root.batteryPercent
        flightMode: root.flightMode
        gpsStatus: root.gpsStatus
        flightTime: root.flightTime
    }

    // 5. Status Banner (ARMED/DISARMED) & Battery/Timer Stats
    StatusOverlay {
        id: statusOverlay
        anchors.fill: parent
        armed: root.armed
        topBatteryPercent: root.topBatteryPercent
        flightTime: root.flightTime
    }
}
