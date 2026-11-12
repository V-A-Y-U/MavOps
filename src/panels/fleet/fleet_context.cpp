#include <MavOps/fleet/fleet.hpp>
#include <MavOps/fleet/internal.hpp>
#include <QVariant>

using namespace mavsdk;

const DroneConfig kDroneConfigs[DRONE_COUNT] = {
    {DRONE_DRISHTI, "Drishti", 14540},
    {DRONE_RAKSHAK, "Rakshak", 14541},
    {DRONE_SAGAR,   "Sagar",   14542},
    {DRONE_JATAYU,  "Jatayu",  14543},
    {DRONE_GARUD,   "Garud",   14544}
};

FleetContext &get_fleet_context()
{
    static FleetContext s_ctx{};
    return s_ctx;
}

int drone_id_to_index(int droneId)
{
    for (int i = 0; i < DRONE_COUNT; ++i) {
        if (kDroneConfigs[i].id == droneId)
            return i;
    }
    return 0;
}

int get_active_drone_id()
{
    return get_fleet_context().activeDroneId;
}

QObject *find_channel_panel(QObject *root)
{
    if (!root)
        return nullptr;
    if (root->objectName() == QLatin1String("channelSelectorPanel"))
        return root;
    QObject *target = root->findChild<QObject *>(QStringLiteral("channelSelectorPanel"));
    if (target)
        return target;
    const auto children = root->findChildren<QObject *>();
    for (auto *child : children) {
        if (child->property("selectedDroneIndex").isValid())
            return child;
    }
    return nullptr;
}
