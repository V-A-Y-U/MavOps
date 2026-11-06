// Shared: button with hover and pressed colours.
import QtQuick

Rectangle {
    id: key

    property string text: ""
    property color textColor: "white"
    property color fillColor: "#333333"
    property color hoverColor: "#444444"
    property color pressedColor: "#222222"

    signal clicked()

    width: label.implicitWidth + 32
    height: 32
    radius: 4
    border.width: 1

    color: mouse.pressed ? pressedColor : (mouse.containsMouse ? hoverColor : fillColor)
    border.color: color

    Text {
        id: label
        anchors.centerIn: parent
        text: key.text
        color: key.textColor
    }

    MouseArea {
        id: mouse
        anchors.fill: parent
        hoverEnabled: true
        cursorShape: Qt.PointingHandCursor
        onClicked: key.clicked()
    }
}
