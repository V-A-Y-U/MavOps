// One half of the WAYPT tab: a titled 2-column table (PARAM style) with an empty grid and its own scrollbar.
import QtQuick
import QtQuick.Controls.Basic

Rectangle {
    id: root

    property string title: ""
    property var columns: ["", ""]
    property string firstKey: ""
    property string secondKey: ""
    property var rows: []
    property int highlightedIndex: -1

    readonly property color gridColour: "#2E2E2E"
    readonly property real rowHeight: 22

    color: "#000000"
    border.width: 1
    border.color: gridColour
    clip: true

    Rectangle {
        id: header
        anchors.top: parent.top
        anchors.left: parent.left
        anchors.right: parent.right
        height: 44
        color: "#161616"

        WayptHeaderBlock {
            anchors.fill: parent
            title: root.title
            columns: root.columns
            showRightBorder: false
        }

        Rectangle {
            anchors.bottom: parent.bottom
            width: parent.width
            height: 1
            color: root.gridColour
        }
    }

    WayptGridLines {
        anchors.fill: listView
        blockCount: 1
        blockWidth: listView.width
        rowHeight: root.rowHeight
        scrollOffset: listView.contentY
    }

    ListView {
        id: listView
        anchors.top: header.bottom
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        anchors.margins: 1
        anchors.topMargin: 0
        clip: true
        model: root.rows

        ScrollBar.vertical: ScrollBar {
            id: vbar
            active: true
            policy: ScrollBar.AsNeeded
            contentItem: Rectangle {
                implicitWidth: 6
                color: vbar.pressed ? "#AAAAAA" : (vbar.hovered ? "#666666" : "#3A3A3A")
            }
        }

        delegate: Rectangle {
            id: rowRect
            required property var modelData
            required property int index
            readonly property bool isHighlighted: index === root.highlightedIndex
            width: listView.width
            height: root.rowHeight
            color: isHighlighted ? "#2A2400" : (rowMouse.containsMouse ? "#141414" : "#000000")

            readonly property int halfWidth: Math.floor(width / 2)

            Text {
                x: 6
                width: rowRect.halfWidth - 10
                height: parent.height
                verticalAlignment: Text.AlignVCenter
                text: rowRect.modelData ? (rowRect.modelData[root.firstKey] || "") : ""
                font.family: "monospace"
                font.pixelSize: 11
                font.bold: rowRect.isHighlighted
                color: rowRect.isHighlighted ? "#FFD600" : "#FFFFFF"
                elide: Text.ElideRight
            }

            Text {
                x: rowRect.halfWidth + 6
                width: rowRect.width - rowRect.halfWidth - 10
                height: parent.height
                verticalAlignment: Text.AlignVCenter
                text: rowRect.modelData ? (rowRect.modelData[root.secondKey] || "") : ""
                font.family: "monospace"
                font.pixelSize: 11
                font.bold: rowRect.isHighlighted
                color: rowRect.isHighlighted ? "#FFD600" : "#FFFFFF"
                elide: Text.ElideRight
            }

            Rectangle { x: rowRect.halfWidth; width: 1; height: parent.height; color: root.gridColour }
            Rectangle { anchors.bottom: parent.bottom; width: parent.width; height: 1; color: root.gridColour }

            MouseArea {
                id: rowMouse
                anchors.fill: parent
                hoverEnabled: true
            }
        }
    }
}
