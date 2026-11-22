import QtQuick
import Esri.Mapping

Panel {
    id: root
    objectName: "mapPanel"
    clip: true

    property real latitude: 0.0
    property real longitude: 0.0
    property real homeDistance: 0.0

    function formatDistance(meters) {
        if (isNaN(meters) || meters <= 0)
            return "0.0 m"
        if (meters < 1000)
            return meters.toFixed(1) + " m"
        return (meters / 1000).toFixed(2) + " km"
    }

    MapView {
        objectName: "mapView"
        anchors.fill: parent
        anchors.margins: 1
    }

    Rectangle {
        id: coordsOverlay
        objectName: "coordsOverlay"
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        anchors.rightMargin: 10
        anchors.bottomMargin: 10

        property real latitude: root.latitude
        property real longitude: root.longitude
        property real homeDistance: root.homeDistance
        property string text: "DIST: " + root.formatDistance(root.homeDistance) + "  LAT: " + root.latitude.toFixed(4) + "°  LON: " + root.longitude.toFixed(4) + "°"

        width: coordsRow.width + 16
        height: coordsRow.height + 8
        radius: 2

        color: "#D914171A"
        border.width: 1
        border.color: "#383C41"

        Row {
            id: coordsRow
            anchors.centerIn: parent
            spacing: 10

            Row {
                spacing: 4
                anchors.verticalCenter: parent.verticalCenter
                Text {
                    text: "DIST:"
                    color: "#8A8A8A"
                    font.pixelSize: 10
                    font.bold: true
                    anchors.verticalCenter: parent.verticalCenter
                }
                Text {
                    objectName: "distText"
                    text: root.formatDistance(root.homeDistance)
                    color: "#FFFFFF"
                    font.pixelSize: 11
                    font.bold: true
                    anchors.verticalCenter: parent.verticalCenter
                }
            }

            Rectangle {
                width: 1
                height: 12
                color: "#383C41"
                anchors.verticalCenter: parent.verticalCenter
            }

            Row {
                spacing: 4
                anchors.verticalCenter: parent.verticalCenter
                Text {
                    text: "LAT:"
                    color: "#8A8A8A"
                    font.pixelSize: 10
                    font.bold: true
                    anchors.verticalCenter: parent.verticalCenter
                }
                Text {
                    objectName: "latText"
                    text: root.latitude.toFixed(4) + "°"
                    color: "#FFFFFF"
                    font.pixelSize: 11
                    font.bold: true
                    anchors.verticalCenter: parent.verticalCenter
                }
            }

            Rectangle {
                width: 1
                height: 12
                color: "#383C41"
                anchors.verticalCenter: parent.verticalCenter
            }

            Row {
                spacing: 4
                anchors.verticalCenter: parent.verticalCenter
                Text {
                    text: "LON:"
                    color: "#8A8A8A"
                    font.pixelSize: 10
                    font.bold: true
                    anchors.verticalCenter: parent.verticalCenter
                }
                Text {
                    objectName: "lonText"
                    text: root.longitude.toFixed(4) + "°"
                    color: "#FFFFFF"
                    font.pixelSize: 11
                    font.bold: true
                    anchors.verticalCenter: parent.verticalCenter
                }
            }
        }
    }
}
