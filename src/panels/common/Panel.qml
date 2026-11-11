// Shared: bordered box with a centred label.
import QtQuick

Rectangle {
    property string label: ""

    color: "transparent"
    border.width: 1
    border.color: "#2E2E2E"
    radius: 0

    Text {
        anchors.centerIn: parent
        text: parent.label
        color: "#8A8A8A"
        font.pixelSize: 11
    }
}
