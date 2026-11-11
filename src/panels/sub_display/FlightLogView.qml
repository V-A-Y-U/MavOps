import QtQuick
import QtQuick.Controls.Basic

Item {
    id: root
    objectName: "flightLogView"

    function setLogLines(lines) {
        logModel.clear();
        for (var i = 0; i < lines.length; i++) {
            logModel.append({ "logText": lines[i] });
        }
        logListView.positionViewAtEnd();
    }

    function appendLog(line) {
        logModel.append({ "logText": line });
        if (logModel.count > 1000) {
            logModel.remove(0);
        }
        logListView.positionViewAtEnd();
    }

    // Outer table container
    Rectangle {
        id: logContainer
        anchors.fill: parent
        color: "#000000"
        border.width: 1
        border.color: "#2E2E2E"
        radius: 0
        clip: true

        // Explicit Left border (z: 10)
        Rectangle {
            id: tableLeftBorder
            anchors.left: parent.left
            anchors.top: parent.top
            anchors.bottom: parent.bottom
            width: 1
            color: "#2E2E2E"
            z: 10
        }

        // Explicit Bottom border (z: 10)
        Rectangle {
            id: tableBottomBorder
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.bottom: parent.bottom
            height: 1
            color: "#2E2E2E"
            z: 10
        }

        // Outer border frame overlay (z: 10)
        Rectangle {
            id: tableOuterFrame
            anchors.fill: parent
            color: "transparent"
            border.width: 1
            border.color: "#2E2E2E"
            radius: 0
            z: 10
        }

        // Header Bar (Gray #161616, height: 22, matching Param table header)
        Rectangle {
            id: headerBar
            anchors.top: parent.top
            anchors.left: parent.left
            anchors.right: parent.right
            height: 22
            color: "#161616"
            radius: 0

            Rectangle {
                anchors.bottom: parent.bottom
                anchors.left: parent.left
                anchors.right: parent.right
                height: 1
                color: "#2E2E2E"
            }

            Row {
                anchors.left: parent.left
                anchors.leftMargin: 8
                anchors.verticalCenter: parent.verticalCenter
                spacing: 6

                Rectangle {
                    width: 5
                    height: 5
                    color: "#00E5FF"
                    radius: 0
                    anchors.verticalCenter: parent.verticalCenter
                }

                Text {
                    text: "MAVLINK STREAM LOGS"
                    font.bold: true
                    font.pixelSize: 11
                    color: "#FFFFFF"
                    anchors.verticalCenter: parent.verticalCenter
                }
            }

            // Line count readout
            Text {
                anchors.right: parent.right
                anchors.rightMargin: 8
                anchors.verticalCenter: parent.verticalCenter
                text: logModel.count + " LINES"
                font.pixelSize: 11
                font.family: "monospace"
                color: "#666666"
            }
        }

        // List Model
        ListModel {
            id: logModel
        }

        // Log Console View with automatic scroll by default
        ListView {
            id: logListView
            anchors.top: headerBar.bottom
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.bottom: parent.bottom
            anchors.margins: 4
            clip: true

            model: logModel

            onCountChanged: {
                logListView.positionViewAtEnd();
            }

            ScrollBar.vertical: ScrollBar {
                id: vbar
                active: true
                policy: ScrollBar.AsNeeded
                contentItem: Rectangle {
                    implicitWidth: 6
                    color: vbar.pressed ? "#AAAAAA" : (vbar.hovered ? "#666666" : "#3A3A3A")
                    radius: 0
                }
            }

            delegate: Item {
                id: logItem
                width: logListView.width
                height: lineText.implicitHeight + 2

                Rectangle {
                    anchors.fill: parent
                    color: itemMouse.containsMouse ? "#111111" : "transparent"
                    radius: 0
                }

                Text {
                    id: lineText
                    anchors.left: parent.left
                    anchors.leftMargin: 6
                    anchors.right: parent.right
                    anchors.rightMargin: 6
                    anchors.verticalCenter: parent.verticalCenter
                    text: model.logText
                    font.family: "monospace"
                    font.pixelSize: 11
                    wrapMode: Text.NoWrap
                    elide: Text.ElideNone

                    // Display everything in white, only error in red and warn in yellow
                    color: {
                        var t = model.logText;
                        if (t.indexOf("|Err  ]") !== -1 || t.indexOf("|Error]") !== -1 || t.indexOf("|ERR") !== -1) {
                            return "#FF5252"; // Red
                        }
                        if (t.indexOf("|Warn ]") !== -1 || t.indexOf("|WARN") !== -1) {
                            return "#FFEB3B"; // Yellow
                        }
                        return "#FFFFFF"; // Everything else in white
                    }
                }

                MouseArea {
                    id: itemMouse
                    anchors.fill: parent
                    hoverEnabled: true
                }
            }

            // Empty state placeholder
            Text {
                anchors.centerIn: parent
                text: "Waiting for MAVLink stream logs..."
                color: "#555555"
                font.pixelSize: 11
                font.family: "monospace"
                visible: logModel.count === 0
            }
        }
    }
}
