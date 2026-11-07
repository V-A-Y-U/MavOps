// Roll & Boresight component: renders the curved bank angle scale, roll pointer, and center aircraft symbol.
import QtQuick

Canvas {
    id: overlayCanvas

    property real roll: 0.0
    readonly property color redAccent: "#EE2222"

    renderStrategy: Canvas.Immediate

    onRollChanged: requestPaint()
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

        // ==========================================
        // 1. ROLL ARC & BANK ANGLE SCALE
        // ==========================================
        var arcRadius = Math.min(w, h) * 0.35;
        var arcCenterY = cy - 8;

        ctx.save();
        ctx.strokeStyle = "#FFFFFF";
        ctx.lineWidth = 1.5;

        // Roll arc from -60 to +60 degrees
        var startRad = (-90 - 60) * Math.PI / 180.0;
        var endRad = (-90 + 60) * Math.PI / 180.0;

        ctx.beginPath();
        ctx.arc(cx, arcCenterY, arcRadius, startRad, endRad, false);
        ctx.stroke();

        // Tick marks & degree numbers
        var rollTicks = [-60, -45, -30, -20, -10, 0, 10, 20, 30, 45, 60];
        ctx.font = "bold 10px sans-serif";
        ctx.textAlign = "center";
        ctx.textBaseline = "middle";

        for (var i = 0; i < rollTicks.length; i++) {
            var angleDeg = rollTicks[i];
            var rad = (-90 + angleDeg) * Math.PI / 180.0;
            var cosA = Math.cos(rad);
            var sinA = Math.sin(rad);

            var tickLen = (angleDeg === 0 || Math.abs(angleDeg) === 30 || Math.abs(angleDeg) === 60) ? 8 : 4;
            ctx.beginPath();
            ctx.moveTo(cx + (arcRadius - tickLen) * cosA, arcCenterY + (arcRadius - tickLen) * sinA);
            ctx.lineTo(cx + arcRadius * cosA, arcCenterY + arcRadius * sinA);
            ctx.stroke();

            if (angleDeg !== 0) {
                var textRadius = arcRadius + 11;
                ctx.fillStyle = "#FFFFFF";
                ctx.fillText(Math.abs(angleDeg).toString(), cx + textRadius * cosA, arcCenterY + textRadius * sinA);
            }
        }

        // Red Roll Pointer (triangle indicates current bank angle)
        ctx.save();
        ctx.translate(cx, arcCenterY);
        ctx.rotate(-overlayCanvas.roll * Math.PI / 180.0);
        ctx.fillStyle = overlayCanvas.redAccent;
        ctx.strokeStyle = overlayCanvas.redAccent;
        ctx.lineWidth = 1.5;
        ctx.beginPath();
        var pY = -arcRadius;
        ctx.moveTo(0, pY);
        ctx.lineTo(-6, pY + 9);
        ctx.lineTo(6, pY + 9);
        ctx.closePath();
        ctx.fill();
        ctx.stroke();
        ctx.restore();

        ctx.restore();

        // ==========================================
        // 2. FIXED CENTER BORESIGHT (AIRCRAFT SYMBOL)
        // ==========================================
        ctx.save();
        ctx.strokeStyle = overlayCanvas.redAccent;
        ctx.lineWidth = 2.5;

        // Inverted center chevron ^
        ctx.beginPath();
        ctx.moveTo(cx - 14, cy + 4);
        ctx.lineTo(cx, cy - 6);
        ctx.lineTo(cx + 14, cy + 4);
        ctx.stroke();

        // Horizontal red wing reference bars
        ctx.beginPath();
        ctx.moveTo(cx - 52, cy);
        ctx.lineTo(cx - 20, cy);
        ctx.moveTo(cx + 20, cy);
        ctx.lineTo(cx + 52, cy);
        ctx.stroke();
        ctx.restore();
    }
}
