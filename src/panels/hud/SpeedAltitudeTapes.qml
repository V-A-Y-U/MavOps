// Speed & Altitude Tapes component: renders vertical airspeed/altitude scales, pointer polygons, and telemetry readouts.
import QtQuick

Canvas {
    id: tapesCanvas

    property real airspeed: 0.0
    property real groundspeed: 0.0
    property real altitude: 0.0
    property real targetAltitude: 0.0
    property real batteryVoltage: 10.00
    property int batteryPercent: 10
    property string flightMode: "Stabilize"
    property string gpsStatus: "GPS: No Fix"
    property string flightTime: "00:00:00"

    readonly property color tapeBgColor: "#731C2834"

    renderStrategy: Canvas.Immediate

    onAirspeedChanged: requestPaint()
    onGroundspeedChanged: requestPaint()
    onAltitudeChanged: requestPaint()
    onTargetAltitudeChanged: requestPaint()
    onBatteryVoltageChanged: requestPaint()
    onBatteryPercentChanged: requestPaint()
    onFlightModeChanged: requestPaint()
    onGpsStatusChanged: requestPaint()
    onFlightTimeChanged: requestPaint()
    onWidthChanged: requestPaint()
    onHeightChanged: requestPaint()

    onPaint: {
        var ctx = getContext('2d');
        ctx.reset();

        var w = width;
        var h = height;
        if (w <= 0 || h <= 0) return;

        var tapeW = 40;
        var tapeMarginY = 54;
        var tapeBottomY = h - 90;
        var tapeH_side = tapeBottomY - tapeMarginY;
        if (tapeH_side <= 0) return;

        var midTapeY = tapeMarginY + tapeH_side / 2;

        // ==========================================
        // 1. LEFT GROUNDSPEED TAPE
        // ==========================================
        ctx.save();
        ctx.fillStyle = tapesCanvas.tapeBgColor;
        ctx.fillRect(4, tapeMarginY, tapeW, tapeH_side);
        ctx.strokeStyle = "#FFFFFF";
        ctx.lineWidth = 1;
        ctx.strokeRect(4, tapeMarginY, tapeW, tapeH_side);

        // Clip scale inside tape bounds
        ctx.save();
        ctx.beginPath();
        ctx.rect(4, tapeMarginY, tapeW, tapeH_side);
        ctx.clip();

        var speedPixelsPerUnit = 8;
        ctx.font = "bold 11px sans-serif";
        ctx.textAlign = "right";
        ctx.textBaseline = "middle";

        var minSpd = Math.max(0, Math.floor(tapesCanvas.groundspeed - 15));
        var maxSpd = Math.ceil(tapesCanvas.groundspeed + 15);

        for (var spd = minSpd; spd <= maxSpd; spd++) {
            var sy = midTapeY - (spd - tapesCanvas.groundspeed) * speedPixelsPerUnit;
            var is5 = (spd % 5 === 0);

            ctx.strokeStyle = "#FFFFFF";
            ctx.lineWidth = is5 ? 1.5 : 1;
            ctx.beginPath();
            ctx.moveTo(4 + tapeW - (is5 ? 11 : 6), sy);
            ctx.lineTo(4 + tapeW, sy);
            ctx.stroke();

            if (is5) {
                ctx.fillStyle = "#FFFFFF";
                ctx.fillText(spd.toString(), 4 + tapeW - 13, sy);
            }
        }
        ctx.restore();

        // Current Groundspeed Pointer Box (Black pointer polygon pointing right)
        var spdBoxW = 34;
        var spdBoxH = 18;
        var spdBoxX = 2;
        var spdBoxY = midTapeY - spdBoxH / 2;

        ctx.fillStyle = "#000000";
        ctx.strokeStyle = "#FFFFFF";
        ctx.lineWidth = 1;
        ctx.beginPath();
        ctx.moveTo(spdBoxX, spdBoxY);
        ctx.lineTo(spdBoxX + spdBoxW - 6, spdBoxY);
        ctx.lineTo(spdBoxX + spdBoxW, midTapeY);
        ctx.lineTo(spdBoxX + spdBoxW - 6, spdBoxY + spdBoxH);
        ctx.lineTo(spdBoxX, spdBoxY + spdBoxH);
        ctx.closePath();
        ctx.fill();
        ctx.stroke();

        ctx.fillStyle = "#FFFFFF";
        ctx.font = "bold 11px sans-serif";
        ctx.textAlign = "center";
        ctx.textBaseline = "middle";
        ctx.fillText(Math.round(tapesCanvas.groundspeed).toString(), spdBoxX + (spdBoxW - 6) / 2, midTapeY);

        // Bottom-Left Telemetry Readouts
        var btmTextX = 8;
        var btmY1 = tapeBottomY + 12;
        ctx.font = "bold 11px sans-serif";
        ctx.textAlign = "left";
        ctx.textBaseline = "top";
        ctx.fillStyle = "#FFFFFF";
        ctx.fillText(tapesCanvas.flightTime, btmTextX, btmY1);
        ctx.fillText("AS " + tapesCanvas.airspeed.toFixed(1), btmTextX, btmY1 + 15);
        ctx.fillText("Bat " + tapesCanvas.batteryVoltage.toFixed(2) + "v " + tapesCanvas.batteryPercent + "%", btmTextX, btmY1 + 30);

        ctx.restore();

        // ==========================================
        // 2. RIGHT ALTITUDE TAPE
        // ==========================================
        var altTapeX = w - tapeW - 4;
        ctx.save();
        ctx.fillStyle = tapesCanvas.tapeBgColor;
        ctx.fillRect(altTapeX, tapeMarginY, tapeW, tapeH_side);
        ctx.strokeStyle = "#FFFFFF";
        ctx.lineWidth = 1;
        ctx.strokeRect(altTapeX, tapeMarginY, tapeW, tapeH_side);

        // Clip scale inside tape bounds
        ctx.save();
        ctx.beginPath();
        ctx.rect(altTapeX, tapeMarginY, tapeW, tapeH_side);
        ctx.clip();

        var altPixelsPerUnit = 8;
        ctx.font = "bold 11px sans-serif";
        ctx.textAlign = "left";
        ctx.textBaseline = "middle";

        var minAlt = Math.floor(tapesCanvas.altitude - 15);
        var maxAlt = Math.ceil(tapesCanvas.altitude + 15);

        for (var aVal = minAlt; aVal <= maxAlt; aVal++) {
            var ay = midTapeY - (aVal - tapesCanvas.altitude) * altPixelsPerUnit;
            var isAlt5 = (aVal % 5 === 0);

            ctx.strokeStyle = "#FFFFFF";
            ctx.lineWidth = isAlt5 ? 1.5 : 1;
            ctx.beginPath();
            ctx.moveTo(altTapeX, ay);
            ctx.lineTo(altTapeX + (isAlt5 ? 11 : 6), ay);
            ctx.stroke();

            if (isAlt5) {
                ctx.fillStyle = "#FFFFFF";
                ctx.fillText(aVal.toString(), altTapeX + 13, ay);
            }
        }

        // Target Altitude Bug (small blue square on left edge of tape)
        var targetAy = midTapeY - (tapesCanvas.targetAltitude - tapesCanvas.altitude) * altPixelsPerUnit;
        ctx.fillStyle = "#0088FF";
        ctx.fillRect(altTapeX - 4, targetAy - 3, 5, 6);

        ctx.restore();

        // Current Altitude Pointer Box (Black pointer polygon pointing left)
        var altBoxW = 34;
        var altBoxH = 18;
        var altBoxX = w - altBoxW - 2;

        ctx.fillStyle = "#000000";
        ctx.strokeStyle = "#FFFFFF";
        ctx.lineWidth = 1;
        ctx.beginPath();
        ctx.moveTo(altBoxX + altBoxW, spdBoxY);
        ctx.lineTo(altBoxX + 6, spdBoxY);
        ctx.lineTo(altBoxX, midTapeY);
        ctx.lineTo(altBoxX + 6, spdBoxY + altBoxH);
        ctx.lineTo(altBoxX + altBoxW, spdBoxY + altBoxH);
        ctx.closePath();
        ctx.fill();
        ctx.stroke();

        ctx.fillStyle = "#FFFFFF";
        ctx.font = "bold 11px sans-serif";
        ctx.textAlign = "center";
        ctx.textBaseline = "middle";
        ctx.fillText(Math.round(tapesCanvas.altitude).toString(), altBoxX + 6 + (altBoxW - 6) / 2, midTapeY);

        // Bottom-Right Telemetry Readouts
        var rTextX = w - 8;
        ctx.font = "bold 12px sans-serif";
        ctx.textAlign = "right";
        ctx.textBaseline = "top";
        ctx.fillStyle = "#FFFFFF";
        ctx.fillText(tapesCanvas.flightMode, rTextX, btmY1);

        ctx.font = "bold 11px sans-serif";
        ctx.fillText("0>C", rTextX, btmY1 + 15);

        // GPS Status
        ctx.fillStyle = (tapesCanvas.gpsStatus.indexOf("Fix") !== -1 && tapesCanvas.gpsStatus.indexOf("No") !== -1) ? "#FFFFFF" : "#33FF55";
        ctx.fillText(tapesCanvas.gpsStatus, rTextX, btmY1 + 32);

        ctx.restore();
    }
}
