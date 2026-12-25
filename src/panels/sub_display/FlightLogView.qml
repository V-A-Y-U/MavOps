import QtQuick
import QtQuick.Controls.Basic

Item {
    id: root
    objectName: "flightLogView"

    property var logLines: []
    property bool pendingClear: false
    property bool pendingReconnect: false

    function setLogLines(lines) {
        root.logLines = lines || [];
        Qt.callLater(function() {
            logListView.positionViewAtEnd();
        });
    }

    function appendLog(line) {
        var next = root.logLines.slice();
        next.push(line);
        if (next.length > 1000) next.shift();
        root.logLines = next;
        Qt.callLater(function() {
            logListView.positionViewAtEnd();
        });
    }

    Rectangle {
        id: logContainer
        anchors.fill: parent
        color: "#000000"
        border.width: 1
        border.color: "#2E2E2E"
        radius: 0
        clip: true

        Rectangle {
            id: headerBar
            anchors.top: parent.top
            anchors.left: parent.left
            anchors.right: parent.right
            height: 22
            color: "#161616"
            z: 5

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
                spacing: 16

                Rectangle {
                    width: clearContent.width + 4
                    height: 18
                    color: "transparent"
                    radius: 0
                    opacity: clearMouse.pressed ? 0.6 : (clearMouse.containsMouse ? 1.0 : 0.85)

                    Row {
                        id: clearContent
                        anchors.centerIn: parent
                        spacing: 5

                        Rectangle {
                            width: 5
                            height: 5
                            color: "#E53935"
                            radius: 0
                            anchors.verticalCenter: parent.verticalCenter
                        }

                        Text {
                            text: "CLEAR"
                            font.bold: true
                            font.pixelSize: 11
                            color: "#FFFFFF"
                            anchors.verticalCenter: parent.verticalCenter
                        }
                    }

                    MouseArea {
                        id: clearMouse
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: Qt.PointingHandCursor
                        onClicked: {
                            root.logLines = [];
                            root.pendingClear = true;
                        }
                    }
                }

                Rectangle {
                    width: reconnectContent.width + 4
                    height: 18
                    color: "transparent"
                    radius: 0
                    opacity: reconnectMouse.pressed ? 0.6 : (reconnectMouse.containsMouse ? 1.0 : 0.85)

                    Row {
                        id: reconnectContent
                        anchors.centerIn: parent
                        spacing: 5

                        Rectangle {
                            width: 5
                            height: 5
                            color: "#2196F3"
                            radius: 0
                            anchors.verticalCenter: parent.verticalCenter
                        }

                        Text {
                            text: "RECONNECT"
                            font.bold: true
                            font.pixelSize: 11
                            color: "#FFFFFF"
                            anchors.verticalCenter: parent.verticalCenter
                        }
                    }

                    MouseArea {
                        id: reconnectMouse
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: Qt.PointingHandCursor
                        onClicked: root.pendingReconnect = true
                    }
                }
            }

            Text {
                anchors.right: parent.right
                anchors.rightMargin: 8
                anchors.verticalCenter: parent.verticalCenter
                text: root.logLines.length + " LINES"
                font.pixelSize: 11; font.family: "monospace"; color: "#666666"
            }
        }

        ListView {
            id: logListView
            anchors.top: headerBar.bottom
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.bottom: parent.bottom
            anchors.margins: 4
            clip: true
            model: root.logLines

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
                    anchors.left: parent.left; anchors.leftMargin: 6
                    anchors.right: parent.right; anchors.rightMargin: 6
                    anchors.verticalCenter: parent.verticalCenter
                    text: modelData
                    font.family: "monospace"; font.pixelSize: 11
                    wrapMode: Text.NoWrap; elide: Text.ElideNone

                    color: {
                        var t = modelData || "";
                        if (t.indexOf("|Err  ]") !== -1 || t.indexOf("|Error]") !== -1 || t.indexOf("|ERR") !== -1)
                            return "#FF5252";
                        if (t.indexOf("|Warn ]") !== -1 || t.indexOf("|WARN") !== -1)
                            return "#FFEB3B";
                        return "#FFFFFF";
                    }
                }

                MouseArea {
                    id: itemMouse
                    anchors.fill: parent
                    hoverEnabled: true
                }
            }

            Text {
                anchors.centerIn: parent
                text: "Waiting for MAVLink stream logs..."
                color: "#555555"
                font.pixelSize: 11; font.family: "monospace"
                visible: root.logLines.length === 0
            }
        }
    }
}
