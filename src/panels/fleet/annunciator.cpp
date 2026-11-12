#include <MavOps/fleet/fleet.hpp>
#include <MavOps/fleet/internal.hpp>
#include <MavOps/hud/telem.hpp>
#include <QMetaObject>
#include <QThread>
#include <QVariant>

using namespace mavsdk;

void sync_active_drone_annunciators()
{
    auto &ctx = get_fleet_context();
    QObject *panel = ctx.channelTarget.data();
    if (!panel)
        return;

    int idx = drone_id_to_index(ctx.activeDroneId);
    const auto &slot = ctx.droneSlots[idx];
    auto telem = getHudTelemetryData(ctx.activeDroneId);

    int mask = 0;
    for (int i = 0; i < DRONE_COUNT; ++i) {
        if (ctx.droneSlots[i].isConnected)
            mask |= (1 << (ctx.droneSlots[i].id - 1));
    }

    QString batBorder = QStringLiteral("#D32F2F"), batBg = QStringLiteral("#3A1E1E"), batText = QStringLiteral("#FF5252");
    QString gpsBorder = QStringLiteral("#D32F2F"), gpsBg = QStringLiteral("#3A1E1E"), gpsText = QStringLiteral("#FF5252");
    QString comBorder = QStringLiteral("#D32F2F"), comBg = QStringLiteral("#3A1E1E"), comText = QStringLiteral("#FF5252");
    bool armed = false;
    bool rtl = false;

    if (slot.isConnected) {
        comBorder = QStringLiteral("#228B22"); comBg = QStringLiteral("#1E3A24"); comText = QStringLiteral("#47FF3D");
        if (telem.batteryPercent > 30) {
            batBorder = QStringLiteral("#228B22"); batBg = QStringLiteral("#1E3A24"); batText = QStringLiteral("#47FF3D");
        } else if (telem.batteryPercent > 15) {
            batBorder = QStringLiteral("#FBC02D"); batBg = QStringLiteral("#3A351E"); batText = QStringLiteral("#FFEB3B");
        }

        if (telem.gpsStatus.contains(QLatin1String("3D")) || telem.gpsStatus.contains(QLatin1String("RTK"))) {
            gpsBorder = QStringLiteral("#228B22"); gpsBg = QStringLiteral("#1E3A24"); gpsText = QStringLiteral("#47FF3D");
        } else if (telem.gpsStatus.contains(QLatin1String("2D"))) {
            gpsBorder = QStringLiteral("#FBC02D"); gpsBg = QStringLiteral("#3A351E"); gpsText = QStringLiteral("#FFEB3B");
        }

        armed = slot.isArmed || slot.isArmPending;
        rtl = slot.isRtl;
    }

    int curId = ctx.activeDroneId;
    bool isConnected = slot.isConnected;
    auto applyProps = [panel, curId, mask, batBorder, batBg, batText, gpsBorder, gpsBg, gpsText, comBorder, comBg, comText, armed, rtl, isConnected]() {
        panel->setProperty("selectedDroneIndex", curId);
        panel->setProperty("connectedMask", mask);
        panel->setProperty("isConnected", isConnected);
        panel->setProperty("batBorderColor", batBorder);
        panel->setProperty("batBgColor", batBg);
        panel->setProperty("batTextColor", batText);
        panel->setProperty("gpsBorderColor", gpsBorder);
        panel->setProperty("gpsBgColor", gpsBg);
        panel->setProperty("gpsTextColor", gpsText);
        panel->setProperty("comBorderColor", comBorder);
        panel->setProperty("comBgColor", comBg);
        panel->setProperty("comTextColor", comText);
        panel->setProperty("isArmed", armed);
        panel->setProperty("isRtl", rtl);
    };

    if (QThread::currentThread() == panel->thread())
        applyProps();
    else
        QMetaObject::invokeMethod(panel, applyProps, Qt::QueuedConnection);
}
