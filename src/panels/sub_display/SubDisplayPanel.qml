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
                font.pixelSize: 13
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

                color: isSelected ? "#1E3A24" : (btnMouse.containsMouse ? "#2A2A2A" : "#1A1A1A")
                border.width: 1
                border.color: isSelected ? "#228B22" : (btnMouse.containsMouse ? "#555555" : "#242930")

                Text {
                    anchors.centerIn: parent
                    text: tabBtn.modelData
                    font.pixelSize: 11
                    font.bold: true
                    color: tabBtn.isSelected ? "#47FF3D" : (btnMouse.containsMouse ? "#FFFFFF" : "#AAAAAA")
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
