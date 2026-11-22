import QtQuick

Window {
    id: window
    visible: true
    visibility: Window.FullScreen
    title: "Ground Control"

    width: 1280
    height: 800
    minimumWidth: 960
    minimumHeight: 600

    color: "#000000"

    readonly property real margin: 16
    readonly property real gap: 16

    readonly property real availableWidth: width - 2 * margin - gap
    readonly property real availableHeight: height - 2 * margin - gap

    readonly property real leftWidth: availableWidth * 0.68
    readonly property real rightWidth: availableWidth - leftWidth
    readonly property real rightX: margin + leftWidth + gap

    readonly property real mapHeight: availableHeight * 0.75
    readonly property real subDisplayY: margin + mapHeight + gap
    readonly property real subDisplayHeight: availableHeight - mapHeight

    readonly property real rightTopHeight: availableHeight * 0.62
    readonly property real hudY: margin + rightTopHeight + gap
    readonly property real hudHeight: availableHeight - rightTopHeight

    Shortcut {
        sequence: "Esc"
        onActivated: Qt.quit()
    }

    MapPanel {
        id: mapPanel
        objectName: "mapPanel"
        x: window.margin
        y: window.margin
        width: window.leftWidth
        height: window.mapHeight

        latitude: hudPanel.latitude
        longitude: hudPanel.longitude
        homeDistance: hudPanel.homeDistance
    }

    CameraPanel {
        id: cameraPanel
        x: window.rightX
        y: window.margin
        width: window.rightWidth
        height: (window.rightTopHeight - window.gap) * 0.65
    }

    ControlPanel {
        id: controlPanel
        objectName: "controlPanel"
        x: window.rightX
        y: cameraPanel.y + cameraPanel.height + window.gap
        width: window.rightWidth
        height: window.rightTopHeight - cameraPanel.height - window.gap
    }

    SubDisplayPanel {
        x: window.margin
        y: window.subDisplayY
        width: window.leftWidth
        height: window.subDisplayHeight

        activeDroneId: controlPanel.selectedDroneIndex
        altitude: hudPanel.altitude
        groundspeed: hudPanel.groundspeed
        airspeed: hudPanel.airspeed
        batteryVoltage: hudPanel.batteryVoltage
        batteryPercent: hudPanel.batteryPercent
        pitch: hudPanel.pitch
        roll: hudPanel.roll
        heading: hudPanel.heading
    }

    HUDPanel {
        id: hudPanel
        x: window.rightX
        y: window.hudY
        width: window.rightWidth
        height: window.hudHeight
    }
}
