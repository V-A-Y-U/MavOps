import QtQuick

Rectangle {
    id: root

    // Telemetry inputs from MAVLink (real data only, no mock data)
    property real altitude: 0.0
    property real groundspeed: 0.0
    property real batteryVoltage: 0.0
    property int batteryPercent: 0
    property real pitch: 0.0
    property real roll: 0.0
    property real heading: 0.0

    // Visibility toggles for each profile
    property bool showAlt: true
    property bool showVel: true
    property bool showBat: true
    property bool showHdg: true
    property bool showPitch: true
    property bool showRoll: true

    // Rolling history buffers (max 60 samples at 1 Hz, empty on start)
    property var altHistory: []
    property var velHistory: []
    property var batHistory: []
    property var hdgHistory: []
    property var pitchHistory: []
    property var rollHistory: []

    // 1px border around the graph container (radius: 0)
    color: "#000000"
    border.width: 1
    border.color: "#2E2E2E"
    radius: 0
    clip: true

    Component.onCompleted: {
        root.sampleTelemetry();
    }

    // 1 Hz Telemetry Sampling Timer
    Timer {
        id: sampleTimer
        interval: 1000 // 1 Hz
        running: true
        repeat: true
        onTriggered: {
            root.sampleTelemetry();
        }
    }

    function sampleTelemetry() {
        // Read directly from real MAVLink inputs — NO mock data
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

    // Normalization mapping to unified 0.0 - 1.0 vertical scale
    // - HDG: 360 deg is 100%, 0 is 0%
    // - VEL: 15 m/s is 100%, 0 m/s is 0%
    // - BAT: 25V is 100%, 0V is 0%
    // - ALT: 100m is 100%, 0m is 0%
    // - PITCH: 60 deg up (+60 deg) is 100%, 60 deg down (-60 deg) is 50%
    // - ROLL: 45 deg left (-45 deg) is 50%, 45 deg right (+45 deg) is 0%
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
            // 25V is 100%, 0V is 0%
            norm = val / 25.0;
            break;
        case "HDG":
            var deg = ((val % 360.0) + 360.0) % 360.0;
            norm = deg / 360.0;
            break;
        case "PITCH":
            // 60 deg up is 100%, 60 deg down is 50%
            norm = (val + 180.0) / 240.0;
            break;
        case "ROLL":
            // 45 deg left is 50%, 45 deg right is 0%
            norm = (45.0 - val) / 180.0;
            break;
        }
        if (norm < 0.0) norm = 0.0;
        if (norm > 1.0) norm = 1.0;
        return norm;
    }

    // =========================================================================
    // 1. TOP LEGEND BAR (Gray "#161616" matching Param table header, White Text)
    // =========================================================================
    Rectangle {
        id: headerBar
        anchors.top: parent.top
        anchors.left: parent.left
        anchors.right: parent.right
        height: 22
        color: "#161616"
        radius: 0

        // Bottom border line for header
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

            // 1. ALT (0m - 100m)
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

            // 2. VEL (0 - 15 m/s)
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

            // 3. BAT (0V = 0%, 25V = 100%)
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

            // 4. HDG (0 deg - 360 deg)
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

            // 5. PITCH (60 deg up = 100%, 60 deg down = 50%)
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

            // 6. ROLL (45 deg left = 50%, 45 deg right = 0%)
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

    // =========================================================================
    // 2. UNIFIED CANVAS (No Hover Slider, Prominent Grid, Normalized 0%-100%)
    // =========================================================================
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

            // 1. Prominent Grid Lines
            ctx.lineWidth = 1.0;

            // Horizontal grid lines (25%, 50%, 75%)
            for (var gy = 1; gy <= 3; gy++) {
                var yLine = Math.round(plotY + (plotH * gy) / 4);
                ctx.strokeStyle = (gy === 2) ? "#2E2E2E" : "#242424"; // Center 50% line emphasized
                ctx.beginPath();
                ctx.moveTo(plotX, yLine);
                ctx.lineTo(plotX + plotW, yLine);
                ctx.stroke();
            }

            // Vertical grid lines (-45s, -30s, -15s)
            for (var gx = 1; gx <= 3; gx++) {
                var xLine = Math.round(plotX + (plotW * gx) / 4);
                ctx.strokeStyle = (gx === 2) ? "#2E2E2E" : "#242424"; // Center -30s line emphasized
                ctx.beginPath();
                ctx.moveTo(xLine, plotY);
                ctx.lineTo(xLine, plotY + plotH);
                ctx.stroke();
            }

            // Profiles definition (Darker tactical colors, thinner lines, normalized scale)
            var profiles = [
                { id: "ALT",   enabled: root.showAlt,   color: "#228B44", data: root.altHistory },
                { id: "VEL",   enabled: root.showVel,   color: "#A67C1E", data: root.velHistory },
                { id: "BAT",   enabled: root.showBat,   color: "#A84805", data: root.batHistory },
                { id: "HDG",   enabled: root.showHdg,   color: "#138D75", data: root.hdgHistory },
                { id: "PITCH", enabled: root.showPitch, color: "#794390", data: root.pitchHistory },
                { id: "ROLL",  enabled: root.showRoll,  color: "#2471A3", data: root.rollHistory }
            ];

            // 2. Draw thin curves (lineWidth = 1.0)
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

                // Draw tiny end point dot (1.5px radius)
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
