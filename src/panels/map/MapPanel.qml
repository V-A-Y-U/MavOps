// Map panel: shows the offline satellite map inside the panel border.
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
