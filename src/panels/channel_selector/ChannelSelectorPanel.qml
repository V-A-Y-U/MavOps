// Drone Fleet Channel Selector Panel: 3x5 grid with weather display, annunciators and fleet selection.
import QtQuick

pragma ComponentBehavior: Bound

Panel {
    id: root

    radius: 0
    color: "#000000"
    clip: true
    label: ""
    border.width: 0

    property int selectedDroneIndex: 1
    signal droneSelected(int droneIndex, string droneName)

    property bool isArmed: false
    property bool isRtl: false
    signal armClicked(bool armed)
    signal rtlClicked(bool rtl)

    // Weather telemetry properties
    property string weatherWind: "080° / 12 KT"
    property string weatherTemp: "24°C"
    property string weatherBaro: "1013 hPa"
    property string weatherVis: "10 KM"
    property string weatherCondition: "CLEAR"

    function selectDrone(droneIndex, droneName) {
        root.selectedDroneIndex = droneIndex
        root.droneSelected(droneIndex, droneName)
    }

    property var drones: [
        { id: 1, name: "Drishti" },
        { id: 2, name: "Rakshak" },
        { id: 3, name: "Sagar" },
        { id: 4, name: "Jatayu" },
        { id: 5, name: "Garud" }
    ]

    // 3 x 5 Grid layout filling the channel selector panel
    Column {
        id: gridLayout
        anchors.fill: parent
        spacing: 6

        readonly property real cellWidth: (width - 4 * spacing) / 5
        readonly property real cellHeight: (height - 2 * spacing) / 3

        // =====================================================================
        // Row 0: Weather Information Display with white 1px border
        // =====================================================================
        Rectangle {
            id: weatherRow
            width: gridLayout.width
            height: gridLayout.cellHeight
            radius: 0
            color: "#000000"
            border.width: 1
            border.color: "#FFFFFF"
            clip: true

            Row {
                anchors.fill: parent
                spacing: gridLayout.spacing

                Repeater {
                    model: [
                        { label: "WIND", value: root.weatherWind },
                        { label: "TEMP", value: root.weatherTemp },
                        { label: "QNH",  value: root.weatherBaro },
                        { label: "VIS",  value: root.weatherVis },
                        { label: "WX",   value: root.weatherCondition }
                    ]

                    Item {
                        required property var modelData
                        required property int index

                        width: gridLayout.cellWidth
                        height: weatherRow.height

                        Column {
                            anchors.centerIn: parent
                            spacing: 2

                            Text {
                                anchors.horizontalCenter: parent.horizontalCenter
                                text: modelData.label
                                font.pixelSize: 11
                                font.bold: true
                                color: "#8A9099"
                            }

                            Text {
                                anchors.horizontalCenter: parent.horizontalCenter
                                text: modelData.value
                                font.pixelSize: 11
                                font.bold: true
                                color: "#FFFFFF"
                            }
                        }
                    }
                }
            }
        }

        // =====================================================================
        // Row 1: BAT (red), GPS (green), COM (yellow), ARM, RTL
        // =====================================================================
        Row {
            width: gridLayout.width
            height: gridLayout.cellHeight
            spacing: gridLayout.spacing

            // Col 0: BAT (Red)
            Rectangle {
                id: batBtn
                width: gridLayout.cellWidth
                height: gridLayout.cellHeight
                radius: 0
                color: batMouse.containsMouse ? "#4A2424" : "#3A1E1E"
                border.width: 1
                border.color: batMouse.containsMouse ? "#E53935" : "#D32F2F"

                Text {
                    anchors.centerIn: parent
                    text: "BAT"
                    font.pixelSize: 11
                    font.bold: true
                    color: batMouse.containsMouse ? "#FF6E6E" : "#FF5252"
                }

                MouseArea {
                    id: batMouse
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor
                }
            }

            // Col 1: GPS (Green)
            Rectangle {
                id: gpsBtn
                width: gridLayout.cellWidth
                height: gridLayout.cellHeight
                radius: 0
                color: gpsMouse.containsMouse ? "#25482D" : "#1E3A24"
                border.width: 1
                border.color: gpsMouse.containsMouse ? "#2ECC71" : "#228B22"

                Text {
                    anchors.centerIn: parent
                    text: "GPS"
                    font.pixelSize: 11
                    font.bold: true
                    color: gpsMouse.containsMouse ? "#69F0AE" : "#47FF3D"
                }

                MouseArea {
                    id: gpsMouse
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor
                }
            }

            // Col 2: COM (Yellow)
            Rectangle {
                id: comBtn
                width: gridLayout.cellWidth
                height: gridLayout.cellHeight
                radius: 0
                color: comMouse.containsMouse ? "#4A4224" : "#3A351E"
                border.width: 1
                border.color: comMouse.containsMouse ? "#FFD54F" : "#FBC02D"

                Text {
                    anchors.centerIn: parent
                    text: "COM"
                    font.pixelSize: 11
                    font.bold: true
                    color: comMouse.containsMouse ? "#FFF59D" : "#FFEB3B"
                }

                MouseArea {
                    id: comMouse
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor
                }
            }

            // Col 3: ARM Button with green indicator like the last row
            Rectangle {
                id: armBtn
                width: gridLayout.cellWidth
                height: gridLayout.cellHeight
                radius: 0
                color: root.isArmed ? "#2D3135" : (armMouse.containsMouse ? "#484D53" : "#383C41")
                border.width: 1
                border.color: armMouse.containsMouse ? "#5A6066" : "#26292D"

                Text {
                    anchors.horizontalCenter: parent.horizontalCenter
                    anchors.verticalCenter: parent.verticalCenter
                    anchors.verticalCenterOffset: -3
                    text: "ARM"
                    font.pixelSize: 11
                    font.bold: true
                    color: root.isArmed ? "#FFFFFF" : (armMouse.containsMouse ? "#FFFFFF" : "#B5B8BC")
                }

                // Green indicator showing whether it is active
                Rectangle {
                    anchors.bottom: parent.bottom
                    anchors.bottomMargin: 5
                    anchors.horizontalCenter: parent.horizontalCenter
                    width: 28
                    height: 4
                    radius: 0
                    color: root.isArmed ? "#00FF66" : "#1C201E"
                    border.width: 0
                }

                MouseArea {
                    id: armMouse
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor
                    onClicked: {
                        root.isArmed = !root.isArmed
                        root.armClicked(root.isArmed)
                    }
                }
            }

            // Col 4: RTL Button with green indicator like the last row
            Rectangle {
                id: rtlBtn
                width: gridLayout.cellWidth
                height: gridLayout.cellHeight
                radius: 0
                color: root.isRtl ? "#2D3135" : (rtlMouse.containsMouse ? "#484D53" : "#383C41")
                border.width: 1
                border.color: rtlMouse.containsMouse ? "#5A6066" : "#26292D"

                Text {
                    anchors.horizontalCenter: parent.horizontalCenter
                    anchors.verticalCenter: parent.verticalCenter
                    anchors.verticalCenterOffset: -3
                    text: "RTL"
                    font.pixelSize: 11
                    font.bold: true
                    color: root.isRtl ? "#FFFFFF" : (rtlMouse.containsMouse ? "#FFFFFF" : "#B5B8BC")
                }

                // Green indicator showing whether it is active
                Rectangle {
                    anchors.bottom: parent.bottom
                    anchors.bottomMargin: 5
                    anchors.horizontalCenter: parent.horizontalCenter
                    width: 28
                    height: 4
                    radius: 0
                    color: root.isRtl ? "#00FF66" : "#1C201E"
                    border.width: 0
                }

                MouseArea {
                    id: rtlMouse
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor
                    onClicked: {
                        root.isRtl = !root.isRtl
                        root.rtlClicked(root.isRtl)
                    }
                }
            }
        }

        // =====================================================================
        // Row 2: 5 fleet channel buttons (Drishti, Rakshak, Sagar, Jatayu, Garud)
        // =====================================================================
        Row {
            width: gridLayout.width
            height: gridLayout.cellHeight
            spacing: gridLayout.spacing

            Repeater {
                model: root.drones

                Rectangle {
                    id: btnItem
                    required property var modelData
                    required property int index

                    readonly property bool isSelected: root.selectedDroneIndex === btnItem.modelData.id

                    width: gridLayout.cellWidth
                    height: gridLayout.cellHeight
                    radius: 0

                    // Cockpit ash button color
                    color: isSelected ? "#2D3135" : (btnMouse.containsMouse ? "#484D53" : "#383C41")
                    border.width: 1
                    border.color: btnMouse.containsMouse ? "#5A6066" : "#26292D"

                    Text {
                        anchors.horizontalCenter: parent.horizontalCenter
                        anchors.verticalCenter: parent.verticalCenter
                        anchors.verticalCenterOffset: -3
                        text: btnItem.modelData.name
                        font.pixelSize: 11
                        font.bold: true
                        color: btnItem.isSelected ? "#FFFFFF" : (btnMouse.containsMouse ? "#FFFFFF" : "#B5B8BC")
                    }

                    // Green indicator showing whether it is selected
                    Rectangle {
                        anchors.bottom: parent.bottom
                        anchors.bottomMargin: 5
                        anchors.horizontalCenter: parent.horizontalCenter
                        width: 28
                        height: 4
                        radius: 0
                        color: btnItem.isSelected ? "#00FF66" : "#1C201E"
                        border.width: 0
                    }

                    MouseArea {
                        id: btnMouse
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: Qt.PointingHandCursor
                        onClicked: {
                            root.selectDrone(btnItem.modelData.id, btnItem.modelData.name)
                        }
                    }
                }
            }
        }
    }
}
