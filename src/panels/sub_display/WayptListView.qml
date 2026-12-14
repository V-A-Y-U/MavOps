// WAYPT tab: one table of 4 blocks (styled like the PARAM tab); each block is split into mission waypoint | survivor point. UI only, empty for now.
import QtQuick
import QtQuick.Controls.Basic

Item {
    id: root
    objectName: "wayptListView"

    property var blockTitles: ["", "", "", ""]
    property var rows: []

    readonly property int blockCount: 4
    readonly property real blockWidth: Math.floor((tableContainer.width - 2) / blockCount)
    readonly property color gridColour: "#2E2E2E"

    Rectangle {
        id: tableContainer
        anchors.fill: parent
        color: "#000000"
        border.width: 1
        border.color: root.gridColour
        radius: 0
        clip: true

        Rectangle {
            id: tableHeader
            anchors.top: parent.top
            anchors.left: parent.left
            anchors.right: parent.right
            height: 44
            color: "#161616"

            Row {
                anchors.fill: parent

                Repeater {
                    model: root.blockCount

                    WayptHeaderBlock {
                        required property int index
                        width: index < root.blockCount - 1 ? root.blockWidth : tableHeader.width - (root.blockCount - 1) * root.blockWidth
                        height: tableHeader.height
                        title: root.blockTitles[index] || ""
                        showRightBorder: index < root.blockCount - 1
                    }
                }
            }

            Rectangle {
                anchors.bottom: parent.bottom
                anchors.left: parent.left
                anchors.right: parent.right
                height: 1
                color: root.gridColour
            }
        }

        WayptGridLines {
            anchors.fill: gridView
            blockCount: root.blockCount
            blockWidth: root.blockWidth
            rowHeight: gridView.cellHeight
            scrollOffset: gridView.contentY
        }

        GridView {
            id: gridView
            anchors.top: tableHeader.bottom
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.bottom: parent.bottom
            clip: true

            cellWidth: root.blockWidth
            cellHeight: 22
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
                id: cellRect
                required property var modelData
                required property int index
                width: gridView.cellWidth
                height: gridView.cellHeight
                color: cellMouse.containsMouse ? "#141414" : "#000000"

                readonly property int halfWidth: Math.floor(width / 2)

                Text {
                    x: 6
                    width: cellRect.halfWidth - 10
                    height: parent.height
                    verticalAlignment: Text.AlignVCenter
                    text: cellRect.modelData ? (cellRect.modelData.waypoint || "") : ""
                    font.family: "monospace"
                    font.pixelSize: 11
                    color: "#FFFFFF"
                    elide: Text.ElideRight
                }

                Text {
                    x: cellRect.halfWidth + 6
                    width: cellRect.width - cellRect.halfWidth - 10
                    height: parent.height
                    verticalAlignment: Text.AlignVCenter
                    text: cellRect.modelData ? (cellRect.modelData.survivor || "") : ""
                    font.family: "monospace"
                    font.pixelSize: 11
                    color: "#FFFFFF"
                    elide: Text.ElideRight
                }

                Rectangle { x: cellRect.halfWidth; width: 1; height: parent.height; color: root.gridColour }
                Rectangle { anchors.right: parent.right; width: 1; height: parent.height; color: root.gridColour; visible: cellRect.index % root.blockCount < root.blockCount - 1 }
                Rectangle { anchors.bottom: parent.bottom; width: parent.width; height: 1; color: root.gridColour }

                MouseArea {
                    id: cellMouse
                    anchors.fill: parent
                    hoverEnabled: true
                }
            }
        }
    }
}
