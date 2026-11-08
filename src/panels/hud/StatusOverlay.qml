// Status Overlay component: renders center ARMED/DISARMED banner and top-right battery/time stats.
import QtQuick

Canvas {
    id: statusCanvas

    property bool armed: false
    property int topBatteryPercent: 22
    property string flightTime: "03:15:31"
    property real tapeHeight: 26

    renderStrategy: Canvas.Immediate

    onArmedChanged: requestPaint()
    onTopBatteryPercentChanged: requestPaint()
    onFlightTimeChanged: requestPaint()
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
        // 1. TOP RIGHT STATUS (Battery & Flight Time)
        // ==========================================
        ctx.save();
        var topStatusX = w - 10;
        var topStatusY = statusCanvas.tapeHeight + 8;

        // Battery bars icon
        ctx.fillStyle = "#22DD44";
        ctx.fillRect(topStatusX - 56, topStatusY + 4, 3, 6);
        ctx.fillRect(topStatusX - 51, topStatusY + 2, 3, 8);
        ctx.fillRect(topStatusX - 46, topStatusY, 3, 10);

        ctx.font = "bold 12px sans-serif";
        ctx.textAlign = "right";
        ctx.textBaseline = "top";
        ctx.fillText(statusCanvas.topBatteryPercent + "%", topStatusX, topStatusY);

        // Flight duration timer
        ctx.fillStyle = "#FFFFFF";
        ctx.font = "11px monospace";
        ctx.fillText(statusCanvas.flightTime, topStatusX, topStatusY + 14);

        ctx.restore();

        // ==========================================
        // 2. CENTER STATUS (ARMED / DISARMED)
        // ==========================================
        ctx.save();
        ctx.font = "900 22px sans-serif";
        ctx.textAlign = "center";
        ctx.textBaseline = "middle";

        var statusStr = statusCanvas.armed ? "ARMED" : "DISARMED";
        var statusCol = statusCanvas.armed ? "#00FF33" : "#FF1111";

        // Dark text outline shadow
        ctx.fillStyle = "rgba(0, 0, 0, 0.75)";
        ctx.fillText(statusStr, cx + 2, cy - 35);
        ctx.fillText(statusStr, cx - 2, cy - 35);
        ctx.fillText(statusStr, cx, cy - 33);
        ctx.fillText(statusStr, cx, cy - 37);

        ctx.fillStyle = statusCol;
        ctx.fillText(statusStr, cx, cy - 35);

        ctx.restore();
    }
}
