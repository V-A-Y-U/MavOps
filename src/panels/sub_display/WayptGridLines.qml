// Empty-grid lines for the WAYPT table: column/block lines down the full height and a row line every rowHeight.
import QtQuick

Item {
    id: root

    property int blockCount: 4
    property real blockWidth: 0
    property real rowHeight: 22
    property real scrollOffset: 0
    readonly property color gridColour: "#2E2E2E"

    clip: true

    Repeater {
        model: root.blockCount * 2 - 1

        Rectangle {
            required property int index
            readonly property int block: Math.floor(index / 2)
            x: index % 2 === 0 ? block * root.blockWidth + Math.floor(root.blockWidth / 3) - 1 : (block + 1) * root.blockWidth - 1
            width: 1
            height: root.height
            color: root.gridColour
        }
    }

    Item {
        y: -(root.scrollOffset % root.rowHeight)
        width: root.width
        height: root.height + root.rowHeight

        Repeater {
            model: Math.ceil(root.height / root.rowHeight) + 1

            Rectangle {
                required property int index
                y: (index + 1) * root.rowHeight - 1
                width: root.width
                height: 1
                color: root.gridColour
            }
        }
    }
}
