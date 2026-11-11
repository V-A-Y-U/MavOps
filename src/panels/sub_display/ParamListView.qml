// FC Parameter Grid view for SubDisplayPanel: displays 3 sets of bordered columns of (name, type, value).
import QtQuick
import QtQuick.Controls.Basic

Item {
    id: root
    objectName: "paramListView"

    property var paramList: []
    property bool isLoading: false
    property string statusText: ""

    readonly property real colSetWidth: Math.floor((tableContainer.width - 2) / 3)
    readonly property real nameRatio: 0.48
    readonly property real typeRatio: 0.20

    // Bounded table container with outer border
    Rectangle {
        id: tableContainer
        anchors.fill: parent
        color: "#000000"
        border.width: 1
        border.color: "#2E2E2E"
        radius: 0
        clip: true

        // Left border of the table
        Rectangle {
            id: tableLeftBorder
            anchors.left: parent.left
            anchors.top: parent.top
            anchors.bottom: parent.bottom
            width: 1
            color: "#2E2E2E"
            z: 10
        }

        // Bottom border of the table
        Rectangle {
            id: tableBottomBorder
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.bottom: parent.bottom
            height: 1
            color: "#2E2E2E"
            z: 10
        }

        // Outer border frame overlay
        Rectangle {
            id: tableOuterFrame
            anchors.fill: parent
            color: "transparent"
            border.width: 1
            border.color: "#2E2E2E"
            radius: 0
            z: 10
        }

        // Table Header (3 sets of bordered columns: NAME, TYPE, VALUE | NAME, TYPE, VALUE | NAME, TYPE, VALUE)
        Rectangle {
            id: tableHeader
            anchors.top: parent.top
            anchors.left: parent.left
            anchors.right: parent.right
            height: 22
            color: "#161616"
            border.width: 0
            radius: 0

            // Bottom border line for header
            Rectangle {
                anchors.bottom: parent.bottom
                anchors.left: parent.left
                anchors.right: parent.right
                height: 1
                color: "#2E2E2E"
            }

            // Left border line for header
            Rectangle {
                anchors.left: parent.left
                anchors.top: parent.top
                anchors.bottom: parent.bottom
                width: 1
                color: "#2E2E2E"
            }

            Row {
                anchors.fill: parent

                // Set 1 Header (Left)
                Item {
                    id: hSet1
                    width: root.colSetWidth
                    height: parent.height

                    readonly property int nameColW: Math.floor(width * root.nameRatio)
                    readonly property int typeColW: Math.floor(width * root.typeRatio)

                    Item {
                        x: 0
                        width: hSet1.nameColW
                        height: parent.height

                        Text {
                            anchors.fill: parent
                            anchors.leftMargin: 6
                            anchors.rightMargin: 4
                            verticalAlignment: Text.AlignVCenter
                            text: "NAME"
                            font.bold: true
                            font.pixelSize: 11
                            color: "#FFFFFF"
                        }
                    }

                    Item {
                        x: hSet1.nameColW
                        width: hSet1.typeColW
                        height: parent.height

                        Text {
                            anchors.fill: parent
                            verticalAlignment: Text.AlignVCenter
                            horizontalAlignment: Text.AlignHCenter
                            text: "TYPE"
                            font.bold: true
                            font.pixelSize: 11
                            color: "#FFFFFF"
                        }
                    }

                    Item {
                        x: hSet1.nameColW + hSet1.typeColW
                        width: parent.width - (hSet1.nameColW + hSet1.typeColW)
                        height: parent.height

                        Text {
                            anchors.fill: parent
                            anchors.leftMargin: 6
                            anchors.rightMargin: 6
                            verticalAlignment: Text.AlignVCenter
                            text: "VALUE"
                            font.bold: true
                            font.pixelSize: 11
                            color: "#FFFFFF"
                        }
                    }

                    // Vertical divider between Set 1 and Set 2
                    Rectangle {
                        anchors.right: parent.right
                        anchors.top: parent.top
                        anchors.bottom: parent.bottom
                        width: 1
                        color: "#2E2E2E"
                    }
                }

                // Set 2 Header (Center)
                Item {
                    id: hSet2
                    width: root.colSetWidth
                    height: parent.height

                    readonly property int nameColW: Math.floor(width * root.nameRatio)
                    readonly property int typeColW: Math.floor(width * root.typeRatio)

                    Item {
                        x: 0
                        width: hSet2.nameColW
                        height: parent.height

                        Text {
                            anchors.fill: parent
                            anchors.leftMargin: 6
                            anchors.rightMargin: 4
                            verticalAlignment: Text.AlignVCenter
                            text: "NAME"
                            font.bold: true
                            font.pixelSize: 11
                            color: "#FFFFFF"
                        }
                    }

                    Item {
                        x: hSet2.nameColW
                        width: hSet2.typeColW
                        height: parent.height

                        Text {
                            anchors.fill: parent
                            verticalAlignment: Text.AlignVCenter
                            horizontalAlignment: Text.AlignHCenter
                            text: "TYPE"
                            font.bold: true
                            font.pixelSize: 11
                            color: "#FFFFFF"
                        }
                    }

                    Item {
                        x: hSet2.nameColW + hSet2.typeColW
                        width: parent.width - (hSet2.nameColW + hSet2.typeColW)
                        height: parent.height

                        Text {
                            anchors.fill: parent
                            anchors.leftMargin: 6
                            anchors.rightMargin: 6
                            verticalAlignment: Text.AlignVCenter
                            text: "VALUE"
                            font.bold: true
                            font.pixelSize: 11
                            color: "#FFFFFF"
                        }
                    }

                    // Vertical divider between Set 2 and Set 3
                    Rectangle {
                        anchors.right: parent.right
                        anchors.top: parent.top
                        anchors.bottom: parent.bottom
                        width: 1
                        color: "#2E2E2E"
                    }
                }

                // Set 3 Header (Right)
                Item {
                    id: hSet3
                    width: parent.width - 2 * root.colSetWidth
                    height: parent.height

                    readonly property int nameColW: Math.floor(width * root.nameRatio)
                    readonly property int typeColW: Math.floor(width * root.typeRatio)

                    Item {
                        x: 0
                        width: hSet3.nameColW
                        height: parent.height

                        Text {
                            anchors.fill: parent
                            anchors.leftMargin: 6
                            anchors.rightMargin: 4
                            verticalAlignment: Text.AlignVCenter
                            text: "NAME"
                            font.bold: true
                            font.pixelSize: 11
                            color: "#FFFFFF"
                        }
                    }

                    Item {
                        x: hSet3.nameColW
                        width: hSet3.typeColW
                        height: parent.height

                        Text {
                            anchors.fill: parent
                            verticalAlignment: Text.AlignVCenter
                            horizontalAlignment: Text.AlignHCenter
                            text: "TYPE"
                            font.bold: true
                            font.pixelSize: 11
                            color: "#FFFFFF"
                        }
                    }

                    Item {
                        x: hSet3.nameColW + hSet3.typeColW
                        width: parent.width - (hSet3.nameColW + hSet3.typeColW)
                        height: parent.height

                        Text {
                            anchors.fill: parent
                            anchors.leftMargin: 6
                            anchors.rightMargin: 6
                            verticalAlignment: Text.AlignVCenter
                            text: "VALUE"
                            font.bold: true
                            font.pixelSize: 11
                            color: "#FFFFFF"
                        }
                    }
                }
            }
        }

        // Parameter Grid (3 items per row with borders around each cell)
        GridView {
            id: gridView
            anchors.top: tableHeader.bottom
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.bottom: parent.bottom
            clip: true

            cellWidth: root.colSetWidth
            cellHeight: 22

            model: root.paramList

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

            delegate: Rectangle {
                id: cellRect
                width: gridView.cellWidth
                height: gridView.cellHeight
                border.width: 0
                radius: 0

                readonly property int colIndex: index % 3
                readonly property int rowIndex: Math.floor(index / 3)
                readonly property int nameColW: Math.floor(width * root.nameRatio)
                readonly property int typeColW: Math.floor(width * root.typeRatio)

                color: cellMouse.containsMouse ? "#141414" : "#000000"

                // 1. NAME Cell
                Item {
                    id: nameCell
                    x: 0
                    y: 0
                    width: cellRect.nameColW
                    height: parent.height

                    Text {
                        anchors.fill: parent
                        anchors.leftMargin: 6
                        anchors.rightMargin: 4
                        verticalAlignment: Text.AlignVCenter
                        text: modelData ? modelData.name : ""
                        font.family: "monospace"
                        font.pixelSize: 11
                        color: "#FFFFFF"
                        elide: Text.ElideRight
                    }
                }

                // 2. TYPE Cell
                Item {
                    id: typeCell
                    x: cellRect.nameColW
                    y: 0
                    width: cellRect.typeColW
                    height: parent.height

                    Text {
                        anchors.fill: parent
                        anchors.leftMargin: 2
                        anchors.rightMargin: 2
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        text: modelData ? modelData.type : ""
                        font.pixelSize: 11
                        color: "#FFFFFF"
                    }
                }

                // 3. VALUE Cell
                Item {
                    id: valueCell
                    x: cellRect.nameColW + cellRect.typeColW
                    y: 0
                    width: parent.width - (cellRect.nameColW + cellRect.typeColW)
                    height: parent.height

                    Text {
                        anchors.fill: parent
                        anchors.leftMargin: 6
                        anchors.rightMargin: 6
                        verticalAlignment: Text.AlignVCenter
                        text: modelData ? modelData.value : ""
                        font.family: "monospace"
                        font.bold: true
                        font.pixelSize: 11
                        color: "#FFFFFF"
                        elide: Text.ElideRight
                    }
                }

                // Bottom horizontal border of cell
                Rectangle {
                    anchors.left: parent.left
                    anchors.right: parent.right
                    anchors.bottom: parent.bottom
                    height: 1
                    color: "#2E2E2E"
                }

                // Left border for column set 0
                Rectangle {
                    anchors.left: parent.left
                    anchors.top: parent.top
                    anchors.bottom: parent.bottom
                    width: 1
                    color: "#2E2E2E"
                    visible: cellRect.colIndex === 0
                }

                // Vertical divider between column sets
                Rectangle {
                    anchors.right: parent.right
                    anchors.top: parent.top
                    anchors.bottom: parent.bottom
                    width: 1
                    color: "#2E2E2E"
                    visible: cellRect.colIndex < 2
                }

                MouseArea {
                    id: cellMouse
                    anchors.fill: parent
                    hoverEnabled: true
                }
            }

            // Empty / loading placeholders
            Text {
                anchors.centerIn: parent
                text: "Loading parameters from Flight Controller..."
                color: "#FFFFFF"
                font.pixelSize: 11
                visible: gridView.count === 0 && root.isLoading
            }

            Text {
                anchors.centerIn: parent
                text: "No parameters available"
                color: "#888888"
                font.pixelSize: 11
                visible: gridView.count === 0 && !root.isLoading
            }
        }
    }
}
