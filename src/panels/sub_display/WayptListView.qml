// WAYPT tab: mission waypoints (NAME, COORDINATES) on the left and survivors (TAG, COORDINATES) on the right; each half scrolls on its own. UI only, empty for now.
import QtQuick

Item {
    id: root
    objectName: "wayptListView"

    property var waypoints: []
    property var survivors: []
    property int activeWaypointIndex: -1

    readonly property real halfWidth: Math.floor((width + 1) / 2)

    WayptHalfTable {
        id: waypointTable
        x: 0
        width: root.halfWidth
        height: root.height
        title: "WAYPOINTS"
        columns: ["NAME", "COORDINATES"]
        firstKey: "name"
        secondKey: "coordinates"
        rows: root.waypoints
        highlightedIndex: root.activeWaypointIndex
    }

    WayptHalfTable {
        x: root.halfWidth - 1
        width: root.width - root.halfWidth + 1
        height: root.height
        title: "SURVIVORS"
        columns: ["TAG", "COORDINATES"]
        firstKey: "tag"
        secondKey: "coordinates"
        rows: root.survivors
    }

    Rectangle {
        x: root.halfWidth - 1
        width: 1
        height: root.height
        color: "#2E2E2E"
        z: 10
    }
}
