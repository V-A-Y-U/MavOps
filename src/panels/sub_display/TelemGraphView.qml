import QtQuick

Rectangle {
    id: root

    property real altitude: 0.0
    property real groundspeed: 0.0
    property real batteryVoltage: 0.0
    property int batteryPercent: 0
    property real pitch: 0.0
    property real roll: 0.0
    property real heading: 0.0

    property bool showAlt: true
    property bool showVel: true
    property bool showBat: true
    property bool showHdg: true
    property bool showPitch: true
    property bool showRoll: true

    property var altHistory: []
    property var velHistory: []
    property var batHistory: []
    property var hdgHistory: []
    property var pitchHistory: []
    property var rollHistory: []

    color: "#000000"
    border.width: 1
    border.color: "#2E2E2E"
    radius: 0
    clip: true

    Component.onCompleted: {
        root.sampleTelemetry();
    }

    Timer {
        id: sampleTimer
        interval: 1000
        running: true
        repeat: true
        onTriggered: {
            root.sampleTelemetry();
        }
    }

    function sampleTelemetry() {
        var curAlt = root.altitude;
        var curVel = root.groundspeed;
        var curBatVolt = root.batteryVoltage;
        var curHdg = root.heading;
        var curPitch = root.pitch;
        var curRoll = root.roll;

        function pushSample(arr, val) {
            var next = arr.slice();
            next.push(val);
            if (next.length > 60) next.shift();
            return next;
        }

        root.altHistory = pushSample(root.altHistory, curAlt);
        root.velHistory = pushSample(root.velHistory, curVel);
        root.batHistory = pushSample(root.batHistory, curBatVolt);
        root.hdgHistory = pushSample(root.hdgHistory, curHdg);
        root.pitchHistory = pushSample(root.pitchHistory, curPitch);
        root.rollHistory = pushSample(root.rollHistory, curRoll);

        canvas.requestPaint();
    }

    function normalizeProfile(profId, val) {
        var norm = 0.0;
        switch (profId) {
        case "ALT":
            norm = val / 100.0;
            break;
        case "VEL":
            norm = val / 15.0;
            break;
        case "BAT":
            norm = val / 25.0;
            break;
        case "HDG":
            var deg = ((val % 360.0) + 360.0) % 360.0;
            norm = deg / 360.0;
            break;
        case "PITCH":
            norm = (val + 180.0) / 240.0;
            break;
        case "ROLL":
            norm = (45.0 - val) / 180.0;
            break;
        }
        if (norm < 0.0) norm = 0.0;
        if (norm > 1.0) norm = 1.0;
        return norm;
    }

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
            radius: 0
        }

        Row {
            anchors.left: parent.left
            anchors.leftMargin: 8
            anchors.verticalCenter: parent.verticalCenter
            spacing: 16

            Rectangle {
                width: altContent.width + 4
                height: 18
                color: "transparent"
                radius: 0
                opacity: root.showAlt ? 1.0 : 0.35

                Row {
                    id: altContent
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
                        text: "ALT"
                        font.bold: true
                        font.pixelSize: 11
                        color: "#FFFFFF"
                        anchors.verticalCenter: parent.verticalCenter
                    }

                    Text {
                        property real val: root.altHistory.length > 0 ? root.altHistory[root.altHistory.length - 1] : root.altitude
                        text: val.toFixed(1) + " m"
                        font.pixelSize: 11
                        font.family: "monospace"
                        color: "#FFFFFF"
                        anchors.verticalCenter: parent.verticalCenter
                    }
                }

                MouseArea {
                    anchors.fill: parent
                    cursorShape: Qt.PointingHandCursor
                    onClicked: {
                        root.showAlt = !root.showAlt;
                        canvas.requestPaint();
                    }
                }
            }

            Rectangle {
                width: velContent.width + 4
                height: 18
                color: "transparent"
                radius: 0
                opacity: root.showVel ? 1.0 : 0.35

                Row {
                    id: velContent
                    anchors.centerIn: parent
                    spacing: 5

                    Rectangle {
                        width: 5
                        height: 5
                        color: "#A67C1E"
                        radius: 0
                        anchors.verticalCenter: parent.verticalCenter
                    }

                    Text {
                        text: "VEL"
                        font.bold: true
                        font.pixelSize: 11
                        color: "#FFFFFF"
                        anchors.verticalCenter: parent.verticalCenter
                    }

                    Text {
                        property real val: root.velHistory.length > 0 ? root.velHistory[root.velHistory.length - 1] : root.groundspeed
                        text: val.toFixed(1) + " m/s"
                        font.pixelSize: 11
                        font.family: "monospace"
                        color: "#FFFFFF"
                        anchors.verticalCenter: parent.verticalCenter
                    }
                }

                MouseArea {
                    anchors.fill: parent
                    cursorShape: Qt.PointingHandCursor
                    onClicked: {
                        root.showVel = !root.showVel;
                        canvas.requestPaint();
                    }
                }
            }

            Rectangle {
                width: batContent.width + 4
                height: 18
                color: "transparent"
                radius: 0
                opacity: root.showBat ? 1.0 : 0.35

                Row {
                    id: batContent
                    anchors.centerIn: parent
                    spacing: 5

                    Rectangle {
                        width: 5
                        height: 5
                        color: "#A84805"
                        radius: 0
                        anchors.verticalCenter: parent.verticalCenter
                    }

                    Text {
                        text: "BAT"
                        font.bold: true
                        font.pixelSize: 11
                        color: "#FFFFFF"
                        anchors.verticalCenter: parent.verticalCenter
                    }

                    Text {
                        property real val: root.batHistory.length > 0 ? root.batHistory[root.batHistory.length - 1] : root.batteryVoltage
                        text: val.toFixed(1) + " V"
                        font.pixelSize: 11
                        font.family: "monospace"
                        color: "#FFFFFF"
                        anchors.verticalCenter: parent.verticalCenter
                    }
                }

                MouseArea {
                    anchors.fill: parent
                    cursorShape: Qt.PointingHandCursor
                    onClicked: {
                        root.showBat = !root.showBat;
                        canvas.requestPaint();
                    }
                }
            }

            Rectangle {
                width: hdgContent.width + 4
                height: 18
                color: "transparent"
                radius: 0
                opacity: root.showHdg ? 1.0 : 0.35

                Row {
                    id: hdgContent
                    anchors.centerIn: parent
                    spacing: 5

                    Rectangle {
                        width: 5
                        height: 5
                        color: "#138D75"
                        radius: 0
                        anchors.verticalCenter: parent.verticalCenter
                    }

                    Text {
                        text: "HDG"
                        font.bold: true
                        font.pixelSize: 11
                        color: "#FFFFFF"
                        anchors.verticalCenter: parent.verticalCenter
                    }

                    Text {
                        property real val: root.hdgHistory.length > 0 ? root.hdgHistory[root.hdgHistory.length - 1] : root.heading
                        text: Math.round(((val % 360.0) + 360.0) % 360.0) + "°"
                        font.pixelSize: 11
                        font.family: "monospace"
                        color: "#FFFFFF"
                        anchors.verticalCenter: parent.verticalCenter
                    }
                }

                MouseArea {
                    anchors.fill: parent
                    cursorShape: Qt.PointingHandCursor
                    onClicked: {
                        root.showHdg = !root.showHdg;
                        canvas.requestPaint();
                    }
                }
            }

            Rectangle {
                width: pitchContent.width + 4
                height: 18
                color: "transparent"
                radius: 0
                opacity: root.showPitch ? 1.0 : 0.35

                Row {
                    id: pitchContent
                    anchors.centerIn: parent
                    spacing: 5

                    Rectangle {
                        width: 5
                        height: 5
                        color: "#794390"
                        radius: 0
                        anchors.verticalCenter: parent.verticalCenter
                    }

                    Text {
                        text: "PITCH"
                        font.bold: true
                        font.pixelSize: 11
                        color: "#FFFFFF"
                        anchors.verticalCenter: parent.verticalCenter
                    }

                    Text {
                        property real val: root.pitchHistory.length > 0 ? root.pitchHistory[root.pitchHistory.length - 1] : root.pitch
                        text: (val >= 0 ? "+" : "") + val.toFixed(1) + "°"
                        font.pixelSize: 11
                        font.family: "monospace"
                        color: "#FFFFFF"
                        anchors.verticalCenter: parent.verticalCenter
                    }
                }

                MouseArea {
                    anchors.fill: parent
                    cursorShape: Qt.PointingHandCursor
                    onClicked: {
                        root.showPitch = !root.showPitch;
                        canvas.requestPaint();
                    }
                }
            }

            Rectangle {
                width: rollContent.width + 4
                height: 18
                color: "transparent"
                radius: 0
                opacity: root.showRoll ? 1.0 : 0.35

                Row {
                    id: rollContent
                    anchors.centerIn: parent
                    spacing: 5

                    Rectangle {
                        width: 5
                        height: 5
                        color: "#2471A3"
                        radius: 0
                        anchors.verticalCenter: parent.verticalCenter
                    }

                    Text {
                        text: "ROLL"
                        font.bold: true
                        font.pixelSize: 11
                        color: "#FFFFFF"
                        anchors.verticalCenter: parent.verticalCenter
                    }

                    Text {
                        property real val: root.rollHistory.length > 0 ? root.rollHistory[root.rollHistory.length - 1] : root.roll
                        text: (val >= 0 ? "+" : "") + val.toFixed(1) + "°"
                        font.pixelSize: 11
                        font.family: "monospace"
                        color: "#FFFFFF"
                        anchors.verticalCenter: parent.verticalCenter
                    }
                }

                MouseArea {
                    anchors.fill: parent
                    cursorShape: Qt.PointingHandCursor
                    onClicked: {
                        root.showRoll = !root.showRoll;
                        canvas.requestPaint();
                    }
                }
            }
        }
    }

    Canvas {
        id: canvas
        anchors.top: headerBar.bottom
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        anchors.margins: 0
        renderTarget: Canvas.FramebufferObject

        onPaint: {
            var ctx = getContext("2d");
            ctx.reset();

            var w = width;
            var h = height;
            if (w <= 10 || h <= 10) return;

            var plotX = 1;
            var plotY = 1;
            var plotW = w - 2;
            var plotH = h - 2;
            if (plotW <= 10 || plotH <= 10) return;

            ctx.lineWidth = 1.0;

            for (var gy = 1; gy <= 3; gy++) {
                var yLine = Math.round(plotY + (plotH * gy) / 4);
                ctx.strokeStyle = (gy === 2) ? "#2E2E2E" : "#242424";
                ctx.beginPath();
                ctx.moveTo(plotX, yLine);
                ctx.lineTo(plotX + plotW, yLine);
                ctx.stroke();
            }

            for (var gx = 1; gx <= 3; gx++) {
                var xLine = Math.round(plotX + (plotW * gx) / 4);
                ctx.strokeStyle = (gx === 2) ? "#2E2E2E" : "#242424";
                ctx.beginPath();
                ctx.moveTo(xLine, plotY);
                ctx.lineTo(xLine, plotY + plotH);
                ctx.stroke();
            }

            var profiles = [
                { id: "ALT",   enabled: root.showAlt,   color: "#228B44", data: root.altHistory },
                { id: "VEL",   enabled: root.showVel,   color: "#A67C1E", data: root.velHistory },
                { id: "BAT",   enabled: root.showBat,   color: "#A84805", data: root.batHistory },
                { id: "HDG",   enabled: root.showHdg,   color: "#138D75", data: root.hdgHistory },
                { id: "PITCH", enabled: root.showPitch, color: "#794390", data: root.pitchHistory },
                { id: "ROLL",  enabled: root.showRoll,  color: "#2471A3", data: root.rollHistory }
            ];

            for (var p = 0; p < profiles.length; p++) {
                var prof = profiles[p];
                if (!prof.enabled || !prof.data || prof.data.length < 2) continue;

                var pts = prof.data;
                var n = pts.length;

                ctx.strokeStyle = prof.color;
                ctx.lineWidth = 1.0;
                ctx.beginPath();

                for (var i = 0; i < n; i++) {
                    var secAgo = n - 1 - i;
                    var px = plotX + plotW - (secAgo / 59.0) * plotW;
                    var norm = root.normalizeProfile(prof.id, pts[i]);
                    var py = plotY + plotH - (norm * plotH);

                    if (i === 0) ctx.moveTo(px, py);
                    else ctx.lineTo(px, py);
                }
                ctx.stroke();

                var lastNorm = root.normalizeProfile(prof.id, pts[n - 1]);
                var lastY = plotY + plotH - (lastNorm * plotH);

                ctx.fillStyle = prof.color;
                ctx.beginPath();
                ctx.arc(plotX + plotW, lastY, 1.5, 0, 2 * Math.PI);
                ctx.fill();
            }
        }
    }
}
