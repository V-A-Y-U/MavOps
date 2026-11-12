import QtQuick
import "../common"

pragma ComponentBehavior: Bound

Panel {
    id: root
    objectName: "controlPanel"

    radius: 0
    color: "#000000"
    clip: true
    label: ""
    border.width: 0

    property int selectedDroneIndex: 1
    signal droneSelected(int droneIndex, string droneName)

    property bool isArmed: false
    property bool isRtl: false
    property bool isConnected: false
    signal armClicked(bool armed)
    signal rtlClicked(bool rtl)

    property int connectedMask: 0
    property color batBorderColor: "#D32F2F"
    property color batBgColor: "#3A1E1E"
    property color batTextColor: "#FF5252"

    property color gpsBorderColor: "#228B22"
    property color gpsBgColor: "#1E3A24"
    property color gpsTextColor: "#47FF3D"

    property color comBorderColor: "#D32F2F"
    property color comBgColor: "#3A1E1E"
    property color comTextColor: "#FF5252"

    Column {
        id: gridLayout
        anchors.fill: parent
        spacing: 6

        readonly property real cellHeight: (height - 2 * spacing) / 3

        WeatherPanel {
            id: weatherPanel
            objectName: "weatherPanel"
            width: gridLayout.width
            height: gridLayout.cellHeight
            spacing: gridLayout.spacing
        }

        AnnunciatorPanel {
            id: annunciatorPanel
            width: gridLayout.width
            height: gridLayout.cellHeight
            spacing: gridLayout.spacing

            batBorderColor: root.batBorderColor
            batBgColor: root.batBgColor
            batTextColor: root.batTextColor

            gpsBorderColor: root.gpsBorderColor
            gpsBgColor: root.gpsBgColor
            gpsTextColor: root.gpsTextColor

            comBorderColor: root.comBorderColor
            comBgColor: root.comBgColor
            comTextColor: root.comTextColor

            isArmed: root.isArmed
            isRtl: root.isRtl
            isConnected: root.isConnected || ((root.connectedMask & (1 << (root.selectedDroneIndex - 1))) !== 0)

            onArmClicked: function(armed) {
                root.isArmed = armed
                root.armClicked(armed)
            }
            onRtlClicked: function(rtl) {
                root.isRtl = rtl
                root.rtlClicked(rtl)
            }
        }

        VehicleSelector {
            id: vehicleSelector
            width: gridLayout.width
            height: gridLayout.cellHeight
            spacing: gridLayout.spacing

            selectedDroneIndex: root.selectedDroneIndex
            connectedMask: root.connectedMask

            onDroneSelected: function(droneIndex, droneName) {
                root.selectedDroneIndex = droneIndex
                root.droneSelected(droneIndex, droneName)
            }
        }
    }
}
