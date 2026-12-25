import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Dialogs

Item {
    id: root
    objectName: "paramListView"

    property var paramList: []
    property bool isLoading: false
    property string statusText: ""
    property string pendingParamFile: ""
    property string pendingSaveParamFile: ""
    property var pendingParamEdit: null
    property int editingIndex: -1
    property bool pendingFetchParams: false
    property bool pendingWriteParams: false

    readonly property real colSetWidth: Math.floor((tableContainer.width - 2) / 3)
    readonly property real nameRatio: 0.48
    readonly property real typeRatio: 0.20

    Rectangle {
        id: tableContainer
        anchors.fill: parent
        color: "#000000"
        border.width: 1
        border.color: "#2E2E2E"
        radius: 0
        clip: true

        Rectangle {
            id: tableLeftBorder
            anchors.left: parent.left
            anchors.top: parent.top
            anchors.bottom: parent.bottom
            width: 1
            color: "#2E2E2E"
            z: 10
        }

        Rectangle {
            id: tableBottomBorder
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.bottom: parent.bottom
            height: 1
            color: "#2E2E2E"
            z: 10
        }

        Rectangle {
            id: tableOuterFrame
            anchors.fill: parent
            color: "transparent"
            border.width: 1
            border.color: "#2E2E2E"
            radius: 0
            z: 10
        }

        Rectangle {
            id: topToolbar
            anchors.top: parent.top
            anchors.left: parent.left
            anchors.right: parent.right
            height: 22
            color: "#161616"

            Row {
                anchors.left: parent.left
                anchors.leftMargin: 8
                anchors.verticalCenter: parent.verticalCenter
                spacing: 16

                Rectangle {
                    id: loadBtn
                    width: loadContent.width + 4
                    height: 18
                    color: "transparent"
                    radius: 0
                    opacity: loadMouse.pressed ? 0.6 : (loadMouse.containsMouse ? 1.0 : 0.85)

                    Row {
                        id: loadContent
                        anchors.centerIn: parent
                        spacing: 5

                        Rectangle {
                            width: 5
                            height: 5
                            color: "#FFFFFF"
                            radius: 0
                            anchors.verticalCenter: parent.verticalCenter
                        }

                        Text {
                            text: "LOAD"
                            font.bold: true
                            font.pixelSize: 11
                            color: "#FFFFFF"
                            anchors.verticalCenter: parent.verticalCenter
                        }
                    }

                    MouseArea {
                        id: loadMouse
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: Qt.PointingHandCursor
                        onClicked: paramFileDialog.open()
                    }
                }

                Rectangle {
                    id: saveBtn
                    width: saveContent.width + 4
                    height: 18
                    color: "transparent"
                    radius: 0
                    opacity: saveMouse.pressed ? 0.6 : (saveMouse.containsMouse ? 1.0 : 0.85)

                    Row {
                        id: saveContent
                        anchors.centerIn: parent
                        spacing: 5

                        Rectangle {
                            width: 5
                            height: 5
                            color: "#228B44"
                            radius: 0
                            anchors.verticalCenter: parent.verticalCenter
                        }

                        Text {
                            text: "SAVE"
                            font.bold: true
                            font.pixelSize: 11
                            color: "#FFFFFF"
                            anchors.verticalCenter: parent.verticalCenter
                        }
                    }

                    MouseArea {
                        id: saveMouse
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: Qt.PointingHandCursor
                        onClicked: saveParamFileDialog.open()
                    }
                }

                Rectangle {
                    id: fetchBtn
                    width: fetchContent.width + 4
                    height: 18
                    color: "transparent"
                    radius: 0
                    opacity: fetchMouse.pressed ? 0.6 : (fetchMouse.containsMouse ? 1.0 : 0.85)

                    Row {
                        id: fetchContent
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
                            text: "FETCH"
                            font.bold: true
                            font.pixelSize: 11
                            color: "#FFFFFF"
                            anchors.verticalCenter: parent.verticalCenter
                        }
                    }

                    MouseArea {
                        id: fetchMouse
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: Qt.PointingHandCursor
                        onClicked: root.pendingFetchParams = true
                    }
                }

                Rectangle {
                    id: writeBtn
                    width: writeContent.width + 4
                    height: 18
                    color: "transparent"
                    radius: 0
                    opacity: writeMouse.pressed ? 0.6 : (writeMouse.containsMouse ? 1.0 : 0.85)

                    Row {
                        id: writeContent
                        anchors.centerIn: parent
                        spacing: 5

                        Rectangle {
                            width: 5
                            height: 5
                            color: "#FFA500"
                            radius: 0
                            anchors.verticalCenter: parent.verticalCenter
                        }

                        Text {
                            text: "WRITE"
                            font.bold: true
                            font.pixelSize: 11
                            color: "#FFFFFF"
                            anchors.verticalCenter: parent.verticalCenter
                        }
                    }

                    MouseArea {
                        id: writeMouse
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: Qt.PointingHandCursor
                        onClicked: root.pendingWriteParams = true
                    }
                }
            }

            Rectangle {
                anchors.bottom: parent.bottom
                anchors.left: parent.left
                anchors.right: parent.right
                height: 1
                color: "#2E2E2E"
            }
        }

        FileDialog {
            id: paramFileDialog
            title: "Load Parameter File"
            nameFilters: ["Parameter files (*.param *.params *.csv *.txt)", "All files (*)"]
            onAccepted: root.pendingParamFile = selectedFile.toString()
        }

        FileDialog {
            id: saveParamFileDialog
            title: "Save Parameter File"
            fileMode: FileDialog.SaveFile
            defaultSuffix: "csv"
            nameFilters: ["CSV files (*.csv)", "Parameter files (*.param *.params *.txt)", "All files (*)"]
            onAccepted: root.pendingSaveParamFile = selectedFile.toString()
        }

        Rectangle {
            id: tableHeader
            anchors.top: topToolbar.bottom
            anchors.left: parent.left
            anchors.right: parent.right
            height: 22
            color: "#161616"
            border.width: 0
            radius: 0

            Rectangle {
                anchors.bottom: parent.bottom
                anchors.left: parent.left
                anchors.right: parent.right
                height: 1
                color: "#2E2E2E"
            }

            Rectangle {
                anchors.left: parent.left
                anchors.top: parent.top
                anchors.bottom: parent.bottom
                width: 1
                color: "#2E2E2E"
            }

            Row {
                anchors.fill: parent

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

                    Rectangle {
                        anchors.right: parent.right
                        anchors.top: parent.top
                        anchors.bottom: parent.bottom
                        width: 1
                        color: "#2E2E2E"
                    }
                }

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

                    Rectangle {
                        anchors.right: parent.right
                        anchors.top: parent.top
                        anchors.bottom: parent.bottom
                        width: 1
                        color: "#2E2E2E"
                    }
                }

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

                Item {
                    id: valueCell
                    x: cellRect.nameColW + cellRect.typeColW
                    y: 0
                    width: parent.width - (cellRect.nameColW + cellRect.typeColW)
                    height: parent.height
                    readonly property bool editing: root.editingIndex === index

                    Rectangle {
                        anchors.fill: parent
                        color: "#1F2D20"
                        visible: valueCell.editing
                    }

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
                        visible: !valueCell.editing
                    }

                    TextInput {
                        id: valueEditor
                        anchors.fill: parent
                        anchors.leftMargin: 6
                        anchors.rightMargin: 6
                        verticalAlignment: Text.AlignVCenter
                        font.family: "monospace"
                        font.bold: true
                        font.pixelSize: 11
                        color: "#FFFFFF"
                        selectionColor: "#228B44"
                        selectedTextColor: "#FFFFFF"
                        selectByMouse: true
                        clip: true
                        visible: valueCell.editing

                        Keys.onReturnPressed: {
                            if (modelData) {
                                root.pendingParamEdit = {
                                    "name": modelData.name,
                                    "type": modelData.type,
                                    "value": text
                                };
                            }
                            root.editingIndex = -1;
                        }
                        Keys.onEnterPressed: {
                            if (modelData) {
                                root.pendingParamEdit = {
                                    "name": modelData.name,
                                    "type": modelData.type,
                                    "value": text
                                };
                            }
                            root.editingIndex = -1;
                        }
                        Keys.onEscapePressed: {
                            root.editingIndex = -1;
                        }
                        onActiveFocusChanged: {
                            if (!activeFocus && valueCell.editing)
                                root.editingIndex = -1;
                        }
                    }

                    MouseArea {
                        anchors.fill: parent
                        z: 5
                        cursorShape: Qt.IBeamCursor
                        visible: !valueCell.editing
                        onPressed: (mouse) => {
                            if (root.editingIndex !== -1 && root.editingIndex !== index)
                                root.editingIndex = -1;
                            mouse.accepted = true;
                        }
                        onDoubleClicked: {
                            valueEditor.text = modelData ? (modelData.value || "") : "";
                            root.editingIndex = index;
                            valueEditor.forceActiveFocus();
                            valueEditor.selectAll();
                        }
                    }
                }

                Rectangle {
                    anchors.left: parent.left
                    anchors.right: parent.right
                    anchors.bottom: parent.bottom
                    height: 1
                    color: "#2E2E2E"
                }

                Rectangle {
                    anchors.left: parent.left
                    anchors.top: parent.top
                    anchors.bottom: parent.bottom
                    width: 1
                    color: "#2E2E2E"
                    visible: cellRect.colIndex === 0
                }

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
                    z: -1
                    hoverEnabled: true
                    onPressed: (mouse) => {
                        if (root.editingIndex !== -1)
                            root.editingIndex = -1;
                        mouse.accepted = false;
                    }
                }
            }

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
