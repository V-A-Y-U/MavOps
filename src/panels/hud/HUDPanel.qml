// Mission Planner style Flight HUD (Head-Up Display) / Primary Flight Display (PFD)
import QtQuick

Rectangle {
    id: root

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
    radius: 6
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
    }

    // 5. Status Banner (ARMED/DISARMED) & Battery/Timer Stats
    StatusOverlay {
        id: statusOverlay
        anchors.fill: parent
        armed: root.armed
        topBatteryPercent: root.topBatteryPercent
        flightTime: root.flightTime
    }

    // 6. Interactive Mouse Control (Drag to adjust attitude, wheel for altitude, double-click to arm/reset)
    MouseArea {
        id: mouseControl
        anchors.fill: parent
        hoverEnabled: true
        cursorShape: pressed ? Qt.ClosedHandCursor : Qt.OpenHandCursor

        property real lastX: 0
        property real lastY: 0

        onPressed: function(mouse) {
            lastX = mouse.x;
            lastY = mouse.y;
        }

        onPositionChanged: function(mouse) {
            if (pressed) {
                var dx = mouse.x - lastX;
                var dy = mouse.y - lastY;
                lastX = mouse.x;
                lastY = mouse.y;

                // Horizontal drag adjusts roll and heading
                root.roll = Math.max(-180, Math.min(180, root.roll + dx * 0.4));
                root.heading = (root.heading + dx * 0.2 + 360) % 360;
                // Vertical drag adjusts pitch
                root.pitch = Math.max(-45, Math.min(45, root.pitch - dy * 0.2));
            }
        }

        onWheel: function(wheel) {
            if (wheel.angleDelta.y > 0) {
                root.altitude += 1.0;
                root.airspeed = Math.max(0, root.airspeed + 0.5);
            } else {
                root.altitude = Math.max(-100, root.altitude - 1.0);
                root.airspeed = Math.max(0, root.airspeed - 0.5);
            }
        }

        onDoubleClicked: {
            root.armed = !root.armed;
            if (root.roll !== 0 || root.pitch !== 0) {
                root.roll = 0;
                root.pitch = 0;
            }
        }
    }
}
