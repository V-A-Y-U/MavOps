import QtQuick

pragma ComponentBehavior: Bound

Row {
    id: root

    property int selectedDroneIndex: 1
    property int connectedMask: 0
    spacing: 6

    property var drones: [
        { id: 1, name: "Drishti" },
        { id: 2, name: "Rakshak" },
        { id: 3, name: "Sagar" },
        { id: 4, name: "Jatayu" },
        { id: 5, name: "Garud" }
    ]

    signal droneSelected(int droneIndex, string droneName)

    function selectDrone(droneIndex, droneName) {
        root.selectedDroneIndex = droneIndex
        root.droneSelected(droneIndex, droneName)
    }

    readonly property real cellWidth: (width - 4 * spacing) / 5

    Repeater {
        visible: false
        model: root.drones

        Rectangle {
            id: btnItem
            required property var modelData
            required property int index

            readonly property bool isSelected: root.selectedDroneIndex === btnItem.modelData.id
            readonly property bool isConnected: (root.connectedMask & (1 << (btnItem.modelData.id - 1))) !== 0

            width: root.cellWidth
            height: root.height
            radius: 0

            color: isSelected ? "#2D3135" : (btnMouse.containsMouse ? "#484D53" : "#383C41")
            border.width: 1
            border.color: btnMouse.containsMouse ? "#5A6066" : "#26292D"

            Rectangle {
                anchors.top: parent.top
                anchors.topMargin: 4
                anchors.right: parent.right
                anchors.rightMargin: 4
                width: 5
                height: 5
                radius: 2.5
                color: btnItem.isConnected ? "#00FF66" : "#444950"
                border.width: 0
            }

            Text {
                anchors.horizontalCenter: parent.horizontalCenter
                anchors.verticalCenter: parent.verticalCenter
                anchors.verticalCenterOffset: -3
                text: btnItem.modelData.name
                font.pixelSize: 11
                font.bold: true
                color: btnItem.isSelected ? "#FFFFFF" : (btnMouse.containsMouse ? "#FFFFFF" : "#B5B8BC")
            }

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
