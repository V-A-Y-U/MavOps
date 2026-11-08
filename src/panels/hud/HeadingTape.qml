// Heading Tape component: renders the top compass ribbon, digital heading value, and turn rate / crosstrack bar.
import QtQuick

Canvas {
    id: headingCanvas

    property real heading: 304.0
    property real turnRate: 0.0
    property real tapeHeight: 26

    readonly property color tapeBgColor: "#731C2834"
    readonly property color redAccent: "#EE2222"

    renderStrategy: Canvas.Immediate

    onHeadingChanged: requestPaint()
    onTurnRateChanged: requestPaint()
    onWidthChanged: requestPaint()
    onHeightChanged: requestPaint()

    onPaint: {
        var ctx = getContext('2d');
        ctx.reset();

        var w = width;
        var h = height;
        if (w <= 0 || h <= 0) return;

        var cx = w / 2;
        var tapeH = headingCanvas.tapeHeight;

        // Background ribbon
        ctx.save();
        ctx.fillStyle = headingCanvas.tapeBgColor;
        ctx.fillRect(0, 0, w, tapeH);
        ctx.strokeStyle = "#FFFFFF";
        ctx.lineWidth = 1;
        ctx.beginPath();
        ctx.moveTo(0, tapeH);
        ctx.lineTo(w, tapeH);
        ctx.stroke();

        // Clip compass markings inside tape bounds
        ctx.save();
        ctx.beginPath();
        ctx.rect(0, 0, w, tapeH);
        ctx.clip();

        var pixelsPerDeg = 4.0;
        var curHdg = (headingCanvas.heading % 360 + 360) % 360;

        ctx.font = "bold 11px sans-serif";
        ctx.textAlign = "center";
        ctx.textBaseline = "top";

        var minH = Math.floor(curHdg - 50);
        var maxH = Math.ceil(curHdg + 50);

        for (var hVal = minH; hVal <= maxH; hVal++) {
            if (hVal % 5 === 0) {
                var normH = (hVal % 360 + 360) % 360;
                var diff = hVal - curHdg;
                var tx = cx + diff * pixelsPerDeg;

                var isMajor15 = (normH % 15 === 0);
                ctx.strokeStyle = "#FFFFFF";
                ctx.lineWidth = isMajor15 ? 1.5 : 1;

                ctx.beginPath();
                ctx.moveTo(tx, tapeH - (isMajor15 ? 9 : 5));
                ctx.lineTo(tx, tapeH);
                ctx.stroke();

                if (isMajor15) {
                    var lbl = normH.toString();
                    if (normH === 0 || normH === 360) lbl = "N";
                    else if (normH === 45) lbl = "NE";
                    else if (normH === 90) lbl = "E";
                    else if (normH === 135) lbl = "SE";
                    else if (normH === 180) lbl = "S";
                    else if (normH === 225) lbl = "SW";
                    else if (normH === 270) lbl = "W";
                    else if (normH === 315) lbl = "NW";

                    ctx.fillStyle = "#FFFFFF";
                    ctx.fillText(lbl, tx, 3);
                }
            }
        }
        ctx.restore();

        // Heading numerical readout at top center (Mission Planner red text)
        var hdgText = Math.round(curHdg).toString();
        while (hdgText.length < 3) hdgText = "0" + hdgText;

        ctx.font = "bold 12px sans-serif";
        ctx.fillStyle = headingCanvas.redAccent;
        ctx.textAlign = "center";
        ctx.textBaseline = "middle";
        ctx.fillText(hdgText, cx, 11);

        // Red caret pointing down below heading tape
        ctx.fillStyle = headingCanvas.redAccent;
        ctx.beginPath();
        ctx.moveTo(cx - 5, tapeH);
        ctx.lineTo(cx + 5, tapeH);
        ctx.lineTo(cx, tapeH + 6);
        ctx.closePath();
        ctx.fill();

        // Crosstrack error & turn rate bar
        var crLineY = tapeH + 15;
        ctx.strokeStyle = "#FFFFFF";
        ctx.lineWidth = 1;
        ctx.beginPath();
        ctx.moveTo(cx - 50, crLineY);
        ctx.lineTo(cx + 50, crLineY);
        for (var ci = -50; ci <= 50; ci += 16) {
            ctx.moveTo(cx + ci, crLineY - 4);
            ctx.lineTo(cx + ci, crLineY + 4);
        }
        ctx.stroke();

        // Turn rate green indicator bar
        ctx.fillStyle = "#22EE44";
        var trOffset = headingCanvas.turnRate * 20;
        ctx.fillRect(cx + trOffset - 2, crLineY - 8, 4, 16);

        ctx.restore();
    }
}
