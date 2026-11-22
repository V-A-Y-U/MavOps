#include <MavOps/hud/internal.hpp>

#include <QDebug>
#include <QMetaObject>

QObject *find_hud_panel(QObject *root)
{
    if (!root)
        return nullptr;

    if (root->objectName() == QLatin1String("hudPanel"))
        return root;

    QObject *target = root->findChild<QObject *>("hudPanel");
    if (target)
        return target;

    const auto children = root->findChildren<QObject *>();
    for (auto *child : children) {
        if (child->property("roll").isValid() && child->property("pitch").isValid()) {
            return child;
        }
    }

    if (root->property("roll").isValid() && root->property("pitch").isValid())
        return root;

    return nullptr;
}

void update_hud_property(const char *name, const QVariant &value)
{
    auto &ctx = get_telem_context();
    QObject *target = ctx.hudTarget.data();
    if (!target)
        return;

    QMetaObject::invokeMethod(target, [target, name, value]() {
        target->setProperty(name, value);
    }, Qt::QueuedConnection);
}

void sync_hud_all_properties()
{
    auto &ctx = get_telem_context();
    QObject *target = ctx.hudTarget.data();
    if (!target)
        return;

    const auto &slot = get_telem_slot(ctx.activeDroneId);
    const auto &d = slot.data;
    double lat = slot.latitude;
    double lon = slot.longitude;
    double homeDist = slot.homeDistance;
    QMetaObject::invokeMethod(target, [target, d, lat, lon, homeDist]() {
        target->setProperty("roll", d.roll);
        target->setProperty("pitch", d.pitch);
        target->setProperty("heading", d.heading);
        target->setProperty("airspeed", d.airspeed);
        target->setProperty("groundspeed", d.groundspeed);
        target->setProperty("altitude", d.altitude);
        target->setProperty("targetAltitude", d.targetAltitude);
        target->setProperty("batteryVoltage", d.batteryVoltage);
        target->setProperty("batteryPercent", d.batteryPercent);
        target->setProperty("topBatteryPercent", d.topBatteryPercent);
        target->setProperty("armed", d.armed);
        target->setProperty("flightMode", d.flightMode);
        target->setProperty("gpsStatus", d.gpsStatus);
        target->setProperty("flightTime", d.flightTime);
        target->setProperty("turnRate", d.turnRate);
        target->setProperty("latitude", lat);
        target->setProperty("longitude", lon);
        target->setProperty("homeDistance", homeDist);
    }, Qt::QueuedConnection);
}
