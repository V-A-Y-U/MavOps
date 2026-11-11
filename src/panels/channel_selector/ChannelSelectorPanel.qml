// Drone Fleet Channel Selector Panel: simple cockpit-ash pushbuttons in the lower row.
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
        { id: 1, name: "Drishti" },
        { id: 2, name: "Rakshak" },
        { id: 3, name: "Sagar" },
        { id: 4, name: "Jatayu" }
    ]

    // Rest of the channel selector panel is kept empty for now

    // Lower row with 4 simple cockpit ash buttons spanning full width with padding between buttons
    Item {
        id: lowerRow
        anchors.bottom: parent.bottom
        anchors.left: parent.left
        anchors.right: parent.right
        height: 44

        Row {
            id: buttonRow
            anchors.fill: parent
            spacing: 6

            readonly property real btnWidth: (width - (root.drones.length - 1) * spacing) / root.drones.length

            Repeater {
                model: root.drones

                Rectangle {
                    id: btnItem
                    required property var modelData
                    required property int index

                    readonly property bool isSelected: root.selectedDroneIndex === btnItem.modelData.id

                    width: buttonRow.btnWidth
                    height: buttonRow.height
                    radius: 0

                    // Cockpit ash button color
                    color: isSelected ? "#2D3135" : (btnMouse.containsMouse ? "#484D53" : "#383C41")
                    border.width: 1
                    border.color: btnMouse.containsMouse ? "#5A6066" : "#26292D"

                    Text {
                        anchors.horizontalCenter: parent.horizontalCenter
                        anchors.verticalCenter: parent.verticalCenter
                        anchors.verticalCenterOffset: -3
                        text: btnItem.modelData.name
                        font.pixelSize: 11
                        font.bold: true
                        color: btnItem.isSelected ? "#FFFFFF" : (btnMouse.containsMouse ? "#FFFFFF" : "#B5B8BC")
                    }

                    // Green indicator showing whether it is selected
                    Rectangle {
                        anchors.bottom: parent.bottom
                        anchors.bottomMargin: 5
                        anchors.horizontalCenter: parent.horizontalCenter
                        width: 28
                        height: 4
                        radius: 0
                        color: btnItem.isSelected ? "#00FF66" : "#1C201E"
                        border.width: 0
                    }

                    MouseArea {
                        id: btnMouse
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: Qt.PointingHandCursor
                        onClicked: {
                            root.selectDrone(btnItem.modelData.id, btnItem.modelData.name)
                        }
                    }
                }
            }
        }
    }
}
