// Main window: places every panel individually with its own x, y, width and height.
import QtQuick

Window {
    id: window
    visible: true
    visibility: Window.FullScreen
    title: "Ground Control"

    width: 1280
    height: 800
    minimumWidth: 960
    minimumHeight: 600

    color: "#000000"

    readonly property real margin: 16
    readonly property real gap: 16

    readonly property real leftWidth: (width - 2 * margin - gap) * 0.68
    readonly property real rightWidth: (width - 2 * margin - gap) - leftWidth
    readonly property real topHeight: (height - 2 * margin - gap) * 0.62
    readonly property real bottomHeight: (height - 2 * margin - gap) - topHeight

    readonly property real rightX: margin + leftWidth + gap
    readonly property real bottomY: margin + topHeight + gap

    Shortcut {
        sequence: "Esc"
        onActivated: Qt.quit()
    }

    MapPanel {
        x: window.margin
        y: window.margin
        width: window.leftWidth
        height: window.topHeight
    }

    CameraPanel {
        id: cameraPanel
        x: window.rightX
        y: window.margin
        width: window.rightWidth
        height: (window.topHeight - window.gap) * 0.65
    }

    ChannelSelectorPanel {
        x: window.rightX
        y: cameraPanel.y + cameraPanel.height + window.gap
        width: window.rightWidth
        height: window.topHeight - cameraPanel.height - window.gap
    }

    CliBtn {
        id: cliBtn
        x: window.margin
        y: window.bottomY
        width: (window.width - 2 * window.margin - window.gap) * 0.28
        height: window.bottomHeight
    }

    SubDisplayPanel {
        x: cliBtn.x + cliBtn.width + window.gap
        y: window.bottomY
        width: window.leftWidth - cliBtn.width - window.gap
        height: window.bottomHeight
    }

    HUDPanel {
        id: hudPanel
        x: window.rightX
        y: window.bottomY
        width: window.rightWidth
        height: window.bottomHeight
    }
}
