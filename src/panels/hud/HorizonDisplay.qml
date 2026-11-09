// Artificial Horizon component: renders Sky, Ground, Horizon line, and Pitch ladder.
import QtQuick

Canvas {
    id: horizonCanvas

    property real roll: 0.0
    property real pitch: 0.0
    property real pitchPixelPerDegree: Math.max(4.0, height * 0.022)

    readonly property color skyColorTop: "#6A89FA"
    readonly property color skyColorBottom: "#86A5FF"
    readonly property color groundColorTop: "#794D25"
    readonly property color groundColorBottom: "#593517"
    readonly property color redAccent: "#EE2222"

    renderStrategy: Canvas.Immediate

    onRollChanged: requestPaint()
    onPitchChanged: requestPaint()
    onWidthChanged: requestPaint()
    onHeightChanged: requestPaint()

    onPaint: {
        var ctx = getContext('2d');
        ctx.reset();

        var w = width;
        var h = height;
        if (w <= 0 || h <= 0) return;

        var cx = w / 2;
        var cy = h / 2;

        ctx.save();
        ctx.beginPath();
        ctx.rect(0, 0, w, h);
        ctx.clip();

        // Translate and rotate with roll and pitch
        ctx.translate(cx, cy);
        ctx.rotate(-horizonCanvas.roll * Math.PI / 180.0);
        ctx.translate(0, horizonCanvas.pitch * horizonCanvas.pitchPixelPerDegree);

        var maxDim = Math.sqrt(w * w + h * h) * 1.5;

        // Sky gradient
        var skyGrad = ctx.createLinearGradient(0, -maxDim, 0, 0);
        skyGrad.addColorStop(0, horizonCanvas.skyColorTop);
        skyGrad.addColorStop(1, horizonCanvas.skyColorBottom);
        ctx.fillStyle = skyGrad;
        ctx.fillRect(-maxDim, -maxDim, maxDim * 2, maxDim);

        // Ground gradient
        var gndGrad = ctx.createLinearGradient(0, 0, 0, maxDim);
        gndGrad.addColorStop(0, horizonCanvas.groundColorTop);
        gndGrad.addColorStop(1, horizonCanvas.groundColorBottom);
        ctx.fillStyle = gndGrad;
        ctx.fillRect(-maxDim, 0, maxDim * 2, maxDim);

        // Horizon Line (0 deg)
        ctx.strokeStyle = "#FFFFFF";
        ctx.lineWidth = 2;
        ctx.beginPath();
        ctx.moveTo(-maxDim, 0);
        ctx.lineTo(maxDim, 0);
        ctx.stroke();

        // Lateral red horizon tick bars (Mission Planner outer horizon marks)
        ctx.strokeStyle = horizonCanvas.redAccent;
        ctx.lineWidth = 3;
        ctx.beginPath();
        ctx.moveTo(-cx * 0.72, 0);
        ctx.lineTo(-cx * 0.48, 0);
        ctx.moveTo(cx * 0.48, 0);
        ctx.lineTo(cx * 0.72, 0);
        ctx.stroke();

        // Center vertical guideline connecting pitch ladder rungs
        ctx.strokeStyle = "rgba(255, 255, 255, 0.45)";
        ctx.lineWidth = 1;
        ctx.beginPath();
        ctx.moveTo(0, -22 * horizonCanvas.pitchPixelPerDegree);
        ctx.lineTo(0, 22 * horizonCanvas.pitchPixelPerDegree);
        ctx.stroke();

        // Pitch ladder rungs: -20 to +20 in steps of 5
        ctx.font = "bold 11px sans-serif";
        ctx.textAlign = "center";
        ctx.textBaseline = "middle";

        for (var deg = -20; deg <= 20; deg += 5) {
            if (deg === 0) continue;
            var py = -deg * horizonCanvas.pitchPixelPerDegree;
            var isMajor = (deg % 10 === 0);
            var halfW = isMajor ? 46 : 22;

            ctx.strokeStyle = "#FFFFFF";
            ctx.lineWidth = 1.5;

            if (deg > 0) {
                // Positive pitch lines (solid with downward end-ticks)
                ctx.beginPath();
                ctx.moveTo(-halfW, py);
                ctx.lineTo(halfW, py);
                if (isMajor) {
                    ctx.moveTo(-halfW, py);
                    ctx.lineTo(-halfW, py + 5);
                    ctx.moveTo(halfW, py);
                    ctx.lineTo(halfW, py + 5);
                }
                ctx.stroke();
            } else {
                // Negative pitch lines (dashed with upward end-ticks)
                ctx.beginPath();
                ctx.setLineDash([5, 4]);
                ctx.moveTo(-halfW, py);
                ctx.lineTo(halfW, py);
                ctx.stroke();
                ctx.setLineDash([]);
                if (isMajor) {
                    ctx.beginPath();
                    ctx.moveTo(-halfW, py);
                    ctx.lineTo(-halfW, py - 5);
                    ctx.moveTo(halfW, py);
                    ctx.lineTo(halfW, py - 5);
                    ctx.stroke();
                }
            }

            // Degree labels on left and right
            ctx.fillStyle = "#FFFFFF";
            ctx.fillText(deg.toString(), -halfW - 14, py);
            ctx.fillText(deg.toString(), halfW + 14, py);
        }

        ctx.restore();
    }
}
