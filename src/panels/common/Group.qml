// Shared: bordered box that holds other panels.
import QtQuick

Rectangle {
    default property alias contents: inner.data

    color: "transparent"
    border.width: 1
    border.color: "#2E2E2E"
    radius: 6

    Item {
        id: inner
        anchors.fill: parent
        anchors.margins: 12
    }
}
