import QtQuick
import Esri.Mapping

Panel {
    clip: true

    MapView {
        objectName: "mapView"
        anchors.fill: parent
        anchors.margins: 1
    }
}
