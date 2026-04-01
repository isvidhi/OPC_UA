import QtQuick
import QtQuick.Controls.Material
import QtQuick.Controls

Window {
    width: 1200
    height: 900
    visible: true
    title: "OPC UA Client"

    Column {
        anchors.fill: parent
        padding: 20
        spacing: 15

        Text { text: "OPC UA Client"; font.pixelSize: 22; font.bold: true }

        Row {
            spacing: 10
            TextField {
                id: serverUrlField
                width: 500
                placeholderText: "opc.tcp://localhost:53530/OPCUA/SimulationServer"
            }
            Button {
                text: "Add Server"
                onClicked: { if (serverUrlField.text !== "") manager.addSession(serverUrlField.text) }
            }
        }

        ScrollView {
            width: parent.width - 40
            height: 550
            clip: true

            Column {
                width: parent.width
                spacing: 10

                Repeater {
                    model: manager.serverList

                    delegate: Rectangle {
                        width: parent.width
                        height: serverColumn.implicitHeight + 20
                        color: manager.currentSession === index ? "#f0f8ff" : "#f5f5f5"
                        radius: 6
                        border.color: manager.currentSession === index ? "#0066cc" : "#dddddd"
                        border.width: 1

                        Column {
                            id: serverColumn
                            anchors.fill: parent
                            anchors.margins: 10
                            spacing: 8

                            Row {
                                spacing: 10
                                Text {
                                    text: "🖥 " + modelData
                                    font.pixelSize: 13; font.bold: true
                                    anchors.verticalCenter: parent.verticalCenter
                                    elide: Text.ElideRight; width: 400
                                }
                                Button { text: "Select"; visible: manager.currentSession !== index; onClicked: manager.selectSession(index) }
                                Button { text: "Remove"; onClicked: manager.removeSession(index) }
                            }

                            Column {
                                visible: manager.currentSession === index
                                spacing: 8
                                width: parent.width

                                Row {
                                    spacing: 10
                                    Text {
                                        text: manager.connected ? "Connected ✅" : "Disconnected ❌"
                                        font.pixelSize: 13
                                        color: manager.connected ? "green" : "red"
                                        anchors.verticalCenter: parent.verticalCenter
                                    }
                                    Button { text: "Connect";      enabled: !manager.connected; onClicked: manager.connectSession() }
                                    Button { text: "Disconnect";   enabled: manager.connected;  onClicked: manager.disconnectSession() }
                                    Button { text: "Browse Nodes"; enabled: manager.connected;  onClicked: manager.browseSession() }
                                }

                                Rectangle {
                                    width: parent.width
                                    height: 350
                                    color: "#fafafa"
                                    border.color: "#cccccc"
                                    radius: 4
                                    clip: true

                                    Text {
                                        visible: nodeListView.count === 0
                                        anchors.centerIn: parent
                                        text: "No nodes — click Browse Nodes"
                                        color: "#999999"; font.pixelSize: 12
                                    }

                                    ListView {
                                        id: nodeListView
                                        anchors.fill: parent
                                        model: manager.flatTreeModel
                                        clip: true
                                        ScrollBar.vertical: ScrollBar { policy: ScrollBar.AsNeeded }

                                        delegate: Rectangle {
                                            id: nodeRow
                                            width: nodeListView.width
                                            height: 44

                                            readonly property string _name:     model.nodeName     ?? ""
                                            readonly property string _nodeId:   model.nodeId       ?? ""
                                            readonly property string _type:     model.nodeType     ?? ""
                                            readonly property int    _depth:    model.nodeDepth    ?? 0
                                            readonly property bool   _expanded: model.nodeExpanded ?? false
                                            readonly property int    _load:     model.loadState    ?? 0
                                            readonly property int _accessLevel: model.accessLevel ?? 0

                                            readonly property string _value: model.nodeValue ?? ""

                                            color: nodeRow._type === "Object"
                                                   ? (nodeRow._expanded ? "#ddeeff" : "#eef6ff")
                                                   : (index % 2 === 0 ? "#f7f7f7" : "#ffffff")

                                            // Hover tint
                                            Rectangle {
                                                anchors.fill: parent; color: "#000000"
                                                opacity: hoverHandler.hovered ? 0.04 : 0
                                                HoverHandler { id: hoverHandler }
                                            }

                                            // Bottom separator
                                            Rectangle {
                                                anchors.bottom: parent.bottom
                                                width: parent.width; height: 1; color: "#e8e8e8"
                                            }

                                            // ── Full row layout ───────────────────────────
                                            Item {
                                                anchors.fill: parent
                                                anchors.leftMargin:  8 + nodeRow._depth * 18
                                                anchors.rightMargin: 8

                                                // Arrow
                                                Item {
                                                    id: arrowItem
                                                    width: 18; height: parent.height
                                                    anchors.left: parent.left
                                                    anchors.verticalCenter: parent.verticalCenter
                                                    visible: nodeRow._type === "Object"
                                                    Text {
                                                        anchors.centerIn: parent
                                                        text: nodeRow._load === 1 ? "⏳"
                                                              : nodeRow._expanded  ? "▼" : "▶"
                                                        font.pixelSize: 10; color: "#555"
                                                    }
                                                }

                                                // Icon
                                                Text {
                                                    id: iconText
                                                    anchors.left: arrowItem.right
                                                    anchors.leftMargin: 4
                                                    anchors.verticalCenter: parent.verticalCenter
                                                    text: nodeRow._type === "Object" ? "📁" : "📄"
                                                    font.pixelSize: 13
                                                }

                                                // Node name
                                                Text {
                                                    id: nameText
                                                    anchors.left: iconText.right
                                                    anchors.leftMargin: 6
                                                    anchors.verticalCenter: parent.verticalCenter
                                                    text: nodeRow._name
                                                    font.pixelSize: 12
                                                    font.bold: nodeRow._type === "Object"
                                                    color: "#222"
                                                    elide: Text.ElideRight
                                                    width: nodeRow._type === "Variable" ? 180 : 300
                                                }

                                                // ── Variable-only: value + buttons ────────
                                                // Value badge
                                                Rectangle {
                                                    id: valueBadge
                                                    visible: nodeRow._type === "Variable"
                                                    anchors.left: nameText.right
                                                    anchors.leftMargin: 12
                                                    anchors.verticalCenter: parent.verticalCenter
                                                    width: 220
                                                    height: 26
                                                    radius: 4
                                                    color: nodeRow._value !== "" ? "#e8f4ff" : "#f0f0f0"
                                                    border.color: nodeRow._value !== "" ? "#99ccff" : "#dddddd"

                                                    Text {
                                                        anchors.fill: parent
                                                        anchors.margins: 6
                                                        verticalAlignment: Text.AlignVCenter
                                                        text: nodeRow._value !== "" ? nodeRow._value : "—"
                                                        font.pixelSize: 11
                                                        color: nodeRow._value !== "" ? "#0055aa" : "#aaaaaa"
                                                        elide: Text.ElideRight
                                                        font.family: "Monospace"
                                                    }
                                                }

                                                // Read button
                                                Button {
                                                    id: readBtn
                                                    visible: nodeRow._type === "Variable"
                                                    anchors.left: valueBadge.right
                                                    anchors.leftMargin: 8
                                                    anchors.verticalCenter: parent.verticalCenter
                                                    text: "Read"
                                                    implicitWidth: 80
                                                    implicitHeight: 32
                                                    onClicked: manager.readNode(nodeRow._nodeId)
                                                }

                                                // Subscribe button
                                                Button {
                                                    id: subscribeBtn
                                                    visible: nodeRow._type === "Variable"
                                                    anchors.left: readBtn.right
                                                    anchors.leftMargin: 6
                                                    anchors.verticalCenter: parent.verticalCenter
                                                    text: "Subscribe"
                                                    implicitWidth: 110
                                                    implicitHeight: 32
                                                    onClicked: manager.subscribeNode(nodeRow._nodeId)
                                                }

                                                // Write input
                                                TextField {
                                                    id: writeField
                                                    visible: nodeRow._type === "Variable" && (nodeRow._accessLevel & 2)
                                                    anchors.left: subscribeBtn.right
                                                    anchors.leftMargin: 8
                                                    anchors.verticalCenter: parent.verticalCenter
                                                    width: 100
                                                    implicitHeight: 32
                                                    placeholderText: "value..."
                                                }

                                                // Write button
                                                Button {
                                                    visible:nodeRow._type === "Variable" && (nodeRow._accessLevel & 2)
                                                    anchors.left: writeField.right
                                                    anchors.leftMargin: 4
                                                    anchors.verticalCenter: parent.verticalCenter
                                                    text: "Write"
                                                    implicitWidth: 70
                                                    implicitHeight: 32
                                                    // green if last write succeeded, red if failed
                                                    background: Rectangle {
                                                        color: model.writeStatus ? "#4CAF50" : "#f44336"
                                                        radius: 4
                                                    }
                                                    contentItem: Text {
                                                        text: "Write"
                                                        color: "white"
                                                        horizontalAlignment: Text.AlignHCenter
                                                        verticalAlignment: Text.AlignVCenter
                                                        font.pixelSize: 12
                                                    }
                                                    onClicked: {
                                                        if (writeField.text !== "")
                                                            manager.writeNode(nodeRow._nodeId, writeField.text)
                                                    }
                                                }
                                            }

                                            // Tap Object rows to expand/collapse
                                            MouseArea {
                                                anchors.fill: parent
                                                enabled: nodeRow._type === "Object"
                                                onClicked: manager.flatTreeModel.toggleExpand(index)
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }

        // ─── Live Subscriptions ───────────────────────────────
        Rectangle {
            width: parent.width - 40
            height: subscribeColumn.implicitHeight + 20
            color: "#f0fff0"; radius: 6
            visible: manager.subscribedList.length > 0
            Column {
                id: subscribeColumn
                anchors.fill: parent; anchors.margins: 10; spacing: 8
                Text { text: "Live Subscriptions"; font.pixelSize: 15; font.bold: true; color: "#006600" }
                Repeater {
                    model: manager.subscribedList
                    delegate: Rectangle {
                        width: subscribeColumn.width; height: 35; radius: 3
                        color: index % 2 === 0 ? "#e0ffe0" : "#f0fff0"
                        Row {
                            anchors.fill: parent; anchors.leftMargin: 10; anchors.rightMargin: 10; spacing: 10
                            Text {
                                anchors.verticalCenter: parent.verticalCenter
                                text: modelData; font.pixelSize: 12
                                elide: Text.ElideRight; width: parent.width - 80
                            }
                            Button {
                                text: "Stop"; anchors.verticalCenter: parent.verticalCenter
                                onClicked: { var p = modelData.split("  →  "); manager.unsubscribeNode(p[0]) }
                            }
                        }
                    }
                }
            }
        }
    }
}
