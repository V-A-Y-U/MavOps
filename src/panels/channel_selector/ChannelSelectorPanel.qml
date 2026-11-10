// Drone Fleet Selector Panel: displays 3 rows for Drishti, Rakshak, and Sagar.
import QtQuick

pragma ComponentBehavior: Bound

Panel {
    id: root

    radius: 0
    color: "#000000"
    clip: true
    label: ""
    border.width: 0

    property int selectedDroneIndex: 1
    signal droneSelected(int droneIndex, string droneName)

    function selectDrone(droneIndex, droneName) {
        root.selectedDroneIndex = droneIndex
        root.droneSelected(droneIndex, droneName)
    }

    property var drones: [
        {
            id: 1,
            name: "Drishti",
            connected: true,
            flightMode: "AUTO",
            coordinates: "12.9716, 77.5946",
            bandwidth: "142 kbps"
        },
        {
            id: 2,
            name: "Rakshak",
            connected: true,
            flightMode: "HOLD",
            coordinates: "12.9734, 77.5960",
            bandwidth: "98 kbps"
        },
        {
            id: 3,
            name: "Sagar",
            connected: true,
            flightMode: "GUIDED",
            coordinates: "12.9698, 77.5925",
            bandwidth: "186 kbps"
        }
    ]

    Column {
        id: droneColumn
        anchors.fill: parent
        spacing: 0

        Repeater {
            model: root.drones

            Rectangle {
                id: droneRow
                required property var modelData
                required property int index

                readonly property bool isSelected: root.selectedDroneIndex === droneRow.modelData.id
                readonly property bool isConnected: droneRow.modelData.connected

                width: droneColumn.width
                height: droneRow.index === 2 ?
                            (droneColumn.height - 2 * Math.floor(droneColumn.height / 3)) :
                            Math.floor(droneColumn.height / 3)
                radius: 0

                color: droneRow.isSelected ? "#122016" : (rowMouse.containsMouse ? "#141414" : "#000000")
                border.width: 0

                MouseArea {
                    id: rowMouse
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor
                    onClicked: {
                        root.selectDrone(droneRow.modelData.id, droneRow.modelData.name)
                    }
                }

                // 1. Radio Indicator (Solid Connected Green / Disconnected Red beacon)
                Rectangle {
                    id: radioIndicator
                    anchors.left: parent.left
                    anchors.leftMargin: 12
                    anchors.verticalCenter: parent.verticalCenter
                    width: 10
                    height: 10
                    radius: 0
                    color: droneRow.isConnected ? "#00FF66" : "#E53935"
                    border.width: 0
                }

                // 2. Drone Name
                Text {
                    id: nameText
                    anchors.left: radioIndicator.right
                    anchors.leftMargin: 10
                    anchors.verticalCenter: parent.verticalCenter
                    width: 60
                    text: droneRow.modelData.name
                    font.bold: true
                    font.pixelSize: 12
                    color: "#FFFFFF"
                    elide: Text.ElideRight
                }

                // 3. Screen Type: Flight Mode
                Rectangle {
                    id: modeScreen
                    anchors.left: nameText.right
                    anchors.leftMargin: 10
                    anchors.verticalCenter: parent.verticalCenter
                    width: 68
                    height: 22
                    radius: 0
                    border.width: 0

                    color: droneRow.isConnected ? "#081320" : "#111111"

                    Text {
                        anchors.centerIn: parent
                        text: droneRow.modelData.flightMode
                        font.pixelSize: 10
                        font.bold: true
                        font.family: "monospace"
                        color: droneRow.isConnected ? "#00E5FF" : "#888888"
                    }
                }

                // 4. Coordinates
                Text {
                    id: coordsText
                    anchors.left: modeScreen.right
                    anchors.right: bwText.left
                    anchors.leftMargin: 14
                    anchors.rightMargin: 14
                    anchors.verticalCenter: parent.verticalCenter
                    text: droneRow.modelData.coordinates
                    font.pixelSize: 11
                    font.family: "monospace"
                    color: droneRow.isConnected ? "#FFFFFF" : "#666666"
                    elide: Text.ElideRight
                }

                // 5. Communication Bandwidth
                Text {
                    id: bwText
                    anchors.right: parent.right
                    anchors.rightMargin: 14
                    anchors.verticalCenter: parent.verticalCenter
                    width: 65
                    text: droneRow.modelData.bandwidth
                    font.pixelSize: 11
                    font.family: "monospace"
                    font.bold: true
                    horizontalAlignment: Text.AlignRight
                    color: droneRow.isConnected ? "#FFFFFF" : "#666666"
                }
            }
        }
    }
}
