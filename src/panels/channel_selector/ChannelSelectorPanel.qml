// Channel selector: channel buttons with a screen placeholder above.
import QtQuick

pragma ComponentBehavior: Bound

Panel {
    id: root

    radius: 0
    color: "#1E1E1E"
    clip: true

    property int channelCount: 8
    property int channel: 1

    signal channelSelected(int channel)

    readonly property color accent: "#228B22"
    readonly property color idle: "#5A5A5A"
    readonly property color boxFill: "#D0D0D0"

    function select(newChannel) {
        root.channel = newChannel
        root.channelSelected(root.channel)
    }

    Rectangle {
        id: screenPlaceholder
        anchors.top: parent.top
        anchors.topMargin: 10
        anchors.left: parent.left
        anchors.leftMargin: 10
        anchors.right: parent.right
        anchors.rightMargin: 10
        anchors.bottom: buttonRow.top
        anchors.bottomMargin: 10
        color: "#0A0D10"
        border.width: 1
        border.color: "#2C3136"
        radius: 0
    }

    Row {
        id: buttonRow
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.bottom: parent.bottom
        anchors.bottomMargin: 10
        spacing: Math.max(4, Math.floor((root.width - 20 - root.channelCount * 32) / (root.channelCount - 1)))

        Repeater {
            model: root.channelCount

            Rectangle {
                id: channelBox
                required property int index

                readonly property bool selected: channelBox.index + 1 === root.channel

                width: 32
                height: 28
                color: selected ? root.accent : root.boxFill
                border.width: 1
                border.color: selected ? root.accent : root.idle

                Text {
                    anchors.centerIn: parent
                    text: channelBox.index + 1
                    color: channelBox.selected ? "white" : "black"
                }

                MouseArea {
                    anchors.fill: parent
                    cursorShape: Qt.PointingHandCursor
                    onClicked: root.select(channelBox.index + 1)
                }
            }
        }
    }
}
