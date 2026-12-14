// One header block of the WAYPT table: a title row (blank for now) over WAYPOINT | SURVIVOR sub-columns.
import QtQuick

Item {
    id: root

    property string title: ""
    property bool showRightBorder: true
    readonly property color gridColour: "#2E2E2E"

    Item {
        id: titleRow
        anchors.top: parent.top
        anchors.left: parent.left
        anchors.right: parent.right
        height: parent.height / 2

        Text {
            anchors.fill: parent
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
            text: root.title
            font.bold: true
            font.pixelSize: 11
            color: "#FFFFFF"
        }

        Rectangle {
            anchors.bottom: parent.bottom
            anchors.left: parent.left
            anchors.right: parent.right
            height: 1
            color: root.gridColour
        }
    }

    Row {
        anchors.top: titleRow.bottom
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom

        Repeater {
            model: ["WAYPOINT", "SURVIVOR"]

            Item {
                id: subHeader
                required property string modelData
                required property int index
                width: index === 0 ? Math.floor(root.width / 2) : root.width - Math.floor(root.width / 2)
                height: parent.height

                Text {
                    anchors.fill: parent
                    anchors.leftMargin: 6
                    verticalAlignment: Text.AlignVCenter
                    text: subHeader.modelData
                    font.bold: true
                    font.pixelSize: 11
                    color: "#FFFFFF"
                }

                Rectangle {
                    anchors.right: parent.right
                    anchors.top: parent.top
                    anchors.bottom: parent.bottom
                    width: 1
                    color: root.gridColour
                    visible: subHeader.index === 0
                }
            }
        }
    }

    Rectangle {
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.bottom: parent.bottom
        width: 1
        color: root.gridColour
        visible: root.showRightBorder
    }
}
