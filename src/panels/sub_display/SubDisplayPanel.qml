import QtQuick

pragma ComponentBehavior: Bound

Panel {
    id: root

    border.width: 0

    property string currentTab: "TELEM"
    signal tabSelected(string tab)

    // Telemetry bindings for real-time graphs
    property real altitude: 0.0
    property real groundspeed: 0.0
    property real airspeed: 0.0
    property real batteryVoltage: 0.0
    property int batteryPercent: 0
    property real pitch: 0.0
    property real roll: 0.0
    property real heading: 0.0

    label: ""

    readonly property var tabs: ["TELEM", "PARAM", "FLOG", "WAYPT"]
    readonly property real buttonSpacing: 6
    readonly property real buttonWidth: 76
    readonly property real buttonGap: 10

    Item {
        id: contentArea
        anchors.left: parent.left
        anchors.top: parent.top
        anchors.bottom: parent.bottom
        anchors.right: buttonColumn.left
        anchors.rightMargin: root.buttonGap
        clip: true

        ParamListView {
            anchors.fill: parent
            visible: root.currentTab === "PARAM"
        }

        // 2. TELEM Tab: Telemetry Overview & Real-Time Graphs
        TelemGraphView {
            anchors.fill: parent
            visible: root.currentTab === "TELEM"
            altitude: root.altitude
            groundspeed: root.groundspeed
            batteryVoltage: root.batteryVoltage
            batteryPercent: root.batteryPercent
            pitch: root.pitch
            roll: root.roll
            heading: root.heading
        }

        // 3. FLOG Tab: Flight Log / MAVLink Stream Logs
        FlightLogView {
            anchors.fill: parent
            visible: root.currentTab === "FLOG"
        }

        Item {
            anchors.fill: parent
            visible: root.currentTab === "WAYPT"

            Text {
                anchors.centerIn: parent
                text: "Waypoints / Mission Plan — 0 waypoints"
                color: "#8A9099"
                font.pixelSize: 11
            }
        }
    }

    Column {
        id: buttonColumn
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.bottom: parent.bottom
        width: root.buttonWidth
        spacing: root.buttonSpacing

        Repeater {
            model: root.tabs

            Rectangle {
                id: tabBtn
                required property string modelData
                required property int index

                readonly property bool isSelected: root.currentTab === modelData

                width: buttonColumn.width
                height: (buttonColumn.height - (root.tabs.length - 1) * buttonColumn.spacing) / root.tabs.length
                radius: 0

                // Cockpit ash button color
                color: isSelected ? "#2D3135" : (btnMouse.containsMouse ? "#484D53" : "#383C41")
                border.width: 1
                border.color: btnMouse.containsMouse ? "#5A6066" : "#26292D"

                Text {
                    anchors.horizontalCenter: parent.horizontalCenter
                    anchors.verticalCenter: parent.verticalCenter
                    anchors.verticalCenterOffset: -3
                    text: tabBtn.modelData
                    font.pixelSize: 11
                    font.bold: true
                    color: tabBtn.isSelected ? "#FFFFFF" : (btnMouse.containsMouse ? "#FFFFFF" : "#B5B8BC")
                }

                // Green indicator showing whether it is selected
                Rectangle {
                    anchors.bottom: parent.bottom
                    anchors.bottomMargin: 5
                    anchors.horizontalCenter: parent.horizontalCenter
                    width: 28
                    height: 4
                    radius: 0
                    color: tabBtn.isSelected ? "#00FF66" : "#1C201E"
                    border.width: 0
                }

                MouseArea {
                    id: btnMouse
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor
                    onClicked: {
                        root.currentTab = tabBtn.modelData
                        root.tabSelected(tabBtn.modelData)
                    }
                }
            }
        }
    }
}
