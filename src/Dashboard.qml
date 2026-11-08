// Main window: places all panels in the dashboard grid.
import QtQuick
import QtQuick.Layouts

Window {
    visible: true
    visibility: Window.FullScreen
    title: "Ground Control"

    width: 1280
    height: 800
    minimumWidth: 960
    minimumHeight: 600

    color: "#000000"

    Shortcut {
        sequence: "Esc"
        onActivated: Qt.quit()
    }

    ColumnLayout {
        id: grid
        anchors.fill: parent
        anchors.margins: 16
        spacing: 16

        RowLayout {
            Layout.fillWidth: true
            Layout.fillHeight: false
            Layout.preferredHeight: (grid.height - grid.spacing) * 0.62
            spacing: 16

            MapPanel {
                Layout.preferredWidth: (grid.width - 16) * 0.68
                Layout.fillHeight: true
            }

            Group {
                Layout.fillWidth: true
                Layout.fillHeight: true

                ColumnLayout {
                    id: cameraColumn
                    anchors.fill: parent
                    spacing: 12

                    CameraPanel {
                        id: cameraPanel
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                    }

                    CliBtn {
                        Layout.fillWidth: true
                        Layout.preferredHeight: (cameraColumn.height - cameraColumn.spacing) * 0.35
                    }
                }
            }
        }

        RowLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 16

            HUDPanel {
                Layout.preferredWidth: (grid.width - 16) * 0.28
                Layout.fillHeight: true
            }

            Group {
                Layout.fillWidth: true
                Layout.fillHeight: true

                RowLayout {
                    id: bottomRow
                    anchors.fill: parent
                    spacing: 12

                    CliPanel {
                        Layout.preferredWidth: (bottomRow.width - 2 * bottomRow.spacing) * 0.3
                        Layout.fillHeight: true
                    }

                    ParameterPanel {
                        Layout.preferredWidth: (bottomRow.width - 2 * bottomRow.spacing) * 0.2
                        Layout.fillHeight: true
                    }

                    LogPanel {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                    }
                }
            }
        }
    }
}
