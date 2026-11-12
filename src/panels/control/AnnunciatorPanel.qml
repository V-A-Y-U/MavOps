import QtQuick

pragma ComponentBehavior: Bound

Row {
    id: root

    property color batBorderColor: "#D32F2F"
    property color batBgColor: "#3A1E1E"
    property color batTextColor: "#FF5252"
    property color gpsBorderColor: "#228B22"
    property color gpsBgColor: "#1E3A24"
    property color gpsTextColor: "#47FF3D"
    property color comBorderColor: "#D32F2F"
    property color comBgColor: "#3A1E1E"
    property color comTextColor: "#FF5252"

    property bool isArmed: false
    property bool isRtl: false
    property bool isConnected: false
    signal armClicked(bool armed)
    signal rtlClicked(bool rtl)

    spacing: 6
    readonly property real cellWidth: (width - 4 * spacing) / 5

    Rectangle {
        id: batBtn
        width: root.cellWidth; height: root.height; radius: 0
        color: batMouse.containsMouse ? Qt.lighter(root.batBgColor, 1.2) : root.batBgColor
        border.width: 4
        border.color: batMouse.containsMouse ? Qt.lighter(root.batBorderColor, 1.2) : root.batBorderColor
        Text {
            anchors.centerIn: parent; text: "BAT"; font.pixelSize: 11; font.bold: true
            color: batMouse.containsMouse ? Qt.lighter(root.batTextColor, 1.2) : root.batTextColor
        }
        MouseArea { id: batMouse; anchors.fill: parent; hoverEnabled: true; cursorShape: Qt.PointingHandCursor }
    }

    Rectangle {
        id: gpsBtn
        width: root.cellWidth; height: root.height; radius: 0
        color: gpsMouse.containsMouse ? Qt.lighter(root.gpsBgColor, 1.2) : root.gpsBgColor
        border.width: 4
        border.color: gpsMouse.containsMouse ? Qt.lighter(root.gpsBorderColor, 1.2) : root.gpsBorderColor
        Text {
            anchors.centerIn: parent; text: "GPS"; font.pixelSize: 11; font.bold: true
            color: gpsMouse.containsMouse ? Qt.lighter(root.gpsTextColor, 1.2) : root.gpsTextColor
        }
        MouseArea { id: gpsMouse; anchors.fill: parent; hoverEnabled: true; cursorShape: Qt.PointingHandCursor }
    }

    Rectangle {
        id: comBtn
        width: root.cellWidth; height: root.height; radius: 0
        color: comMouse.containsMouse ? Qt.lighter(root.comBgColor, 1.2) : root.comBgColor
        border.width: 4
        border.color: comMouse.containsMouse ? Qt.lighter(root.comBorderColor, 1.2) : root.comBorderColor
        Text {
            anchors.centerIn: parent; text: "COM"; font.pixelSize: 11; font.bold: true
            color: comMouse.containsMouse ? Qt.lighter(root.comTextColor, 1.2) : root.comTextColor
        }
        MouseArea { id: comMouse; anchors.fill: parent; hoverEnabled: true; cursorShape: Qt.PointingHandCursor }
    }

    Rectangle {
        id: armBtn
        width: root.cellWidth; height: root.height; radius: 0
        color: (root.isConnected && root.isArmed) ? "#2D3135" : (armMouse.containsMouse && root.isConnected ? "#484D53" : "#383C41")
        border.width: 1
        border.color: (armMouse.containsMouse && root.isConnected) ? "#5A6066" : "#26292D"
        Text {
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.verticalCenter: parent.verticalCenter; anchors.verticalCenterOffset: -3
            text: "ARM"; font.pixelSize: 11; font.bold: true
            color: (root.isConnected && root.isArmed) ? "#FFFFFF" : ((armMouse.containsMouse && root.isConnected) ? "#FFFFFF" : "#B5B8BC")
        }
        Rectangle {
            anchors.bottom: parent.bottom; anchors.bottomMargin: 5; anchors.horizontalCenter: parent.horizontalCenter
            width: 28; height: 4; radius: 0; border.width: 0
            color: (root.isConnected && root.isArmed) ? "#00FF66" : "#1C201E"
        }
        MouseArea {
            id: armMouse; anchors.fill: parent; hoverEnabled: true
            cursorShape: root.isConnected ? Qt.PointingHandCursor : Qt.ArrowCursor
            onClicked: {
                if (!root.isConnected) return;
                root.armClicked(!root.isArmed);
            }
        }
    }

    Rectangle {
        id: rtlBtn
        width: root.cellWidth; height: root.height; radius: 0
        color: (root.isConnected && root.isRtl) ? "#2D3135" : (rtlMouse.containsMouse && root.isConnected ? "#484D53" : "#383C41")
        border.width: 1
        border.color: (rtlMouse.containsMouse && root.isConnected) ? "#5A6066" : "#26292D"
        Text {
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.verticalCenter: parent.verticalCenter; anchors.verticalCenterOffset: -3
            text: "RTL"; font.pixelSize: 11; font.bold: true
            color: (root.isConnected && root.isRtl) ? "#FFFFFF" : ((rtlMouse.containsMouse && root.isConnected) ? "#FFFFFF" : "#B5B8BC")
        }
        Rectangle {
            anchors.bottom: parent.bottom; anchors.bottomMargin: 5; anchors.horizontalCenter: parent.horizontalCenter
            width: 28; height: 4; radius: 0; border.width: 0
            color: (root.isConnected && root.isRtl) ? "#00FF66" : "#1C201E"
        }
        MouseArea {
            id: rtlMouse; anchors.fill: parent; hoverEnabled: true
            cursorShape: root.isConnected ? Qt.PointingHandCursor : Qt.ArrowCursor
            onClicked: {
                if (!root.isConnected) return;
                root.rtlClicked(!root.isRtl);
            }
        }
    }
}
