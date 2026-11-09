// Channel selector: 8-step slider; drag the arrow (or click a box) to pick a channel.
import QtQuick
import QtQuick.Controls.Basic

pragma ComponentBehavior: Bound

Panel {
    id: root

    property int channelCount: 8
    readonly property int channel: slider.value

    signal channelSelected(int channel)

    readonly property color accent: '#47ff3d'
    readonly property color idle: "#5A5A5A"
    readonly property color boxFill: "#3A3A3A"
    readonly property real stopSpacing: slider.width / (channelCount - 1)

    function select(newChannel) {
        slider.value = newChannel
        root.channelSelected(root.channel)
    }

    Item {
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.leftMargin: 28
        anchors.rightMargin: 28
        anchors.verticalCenter: parent.verticalCenter
        height: slider.height + 30

        Slider {
            id: slider
            width: parent.width
            height: 46
            padding: 0
            from: 1
            to: root.channelCount
            stepSize: 1
            snapMode: Slider.SnapAlways
            value: 1
            onMoved: root.channelSelected(root.channel)

            background: Item {
                Rectangle { y: 14; width: parent.width; height: 2; color: root.idle }
                Rectangle { y: 19; width: parent.width; height: 2; color: root.idle }

                Repeater {
                    model: root.channelCount

                    Rectangle {
                        required property int index

                        x: index * root.stopSpacing - width / 2
                        y: 21
                        width: 2
                        height: slider.height - y
                        color: root.idle
                    }
                }
            }

            handle: Canvas {
                x: slider.visualPosition * slider.availableWidth - width / 2
                y: 0
                width: 18
                height: 13
                onPaint: {
                    const ctx = getContext("2d")
                    ctx.reset()
                    ctx.fillStyle = root.accent
                    ctx.beginPath()
                    ctx.moveTo(0, 0)
                    ctx.lineTo(width, 0)
                    ctx.lineTo(width / 2, height)
                    ctx.closePath()
                    ctx.fill()
                }
            }
        }

        Repeater {
            model: root.channelCount

            Rectangle {
                id: channelBox
                required property int index

                readonly property bool selected: index + 1 === root.channel

                x: index * root.stopSpacing - width / 2
                y: slider.height
                width: Math.min(32, root.stopSpacing - 4)
                height: 28
                radius: 4
                color: selected ? root.accent : root.boxFill
                border.width: 1
                border.color: selected ? root.accent : root.idle

                Text {
                    anchors.centerIn: parent
                    text: channelBox.index + 1
                    color: parent.selected ? "white" : "#CFCFCF"
                }

                MouseArea {
                    anchors.fill: parent
                    cursorShape: Qt.PointingHandCursor
                    onClicked: root.select(parent.index + 1)
                }
            }
        }
    }
}
