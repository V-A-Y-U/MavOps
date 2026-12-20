#include <MavOps/waypt/waypt.hpp>
#include <MavOps/fleet/fleet.hpp>
#include <mavsdk/plugins/mission_raw/mission_raw.hpp>
#include <QDebug>
#include <QMetaObject>
#include <QPointer>
#include <QVariantList>
#include <QVariantMap>
#include <mutex>

using namespace mavsdk;

namespace {

struct WayptDroneState {
    std::shared_ptr<System> system{nullptr};
    std::unique_ptr<MissionRaw> mission{nullptr};
    QVariantList rows{};
    bool isConnected{false};
    bool isDownloading{false};
};

QPointer<QObject> g_wayptView{nullptr};
WayptDroneState g_states[DRONE_COUNT]{};
int g_activeDroneId{DRONE_DRISHTI};
std::mutex g_mutex;

void pushRowsToUi(const QVariantList &rows)
{
    if (!g_wayptView)
        return;

    QPointer<QObject> view = g_wayptView;
    QMetaObject::invokeMethod(view, [view, rows]() {
        if (view)
            view->setProperty("waypoints", rows);
    }, Qt::QueuedConnection);
}

void startMissionDownload(int idx)
{
    if (idx < 0 || idx >= DRONE_COUNT)
        return;

    MissionRaw *missionPtr = nullptr;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        auto &st = g_states[idx];
        if (!st.mission || !st.isConnected || st.isDownloading)
            return;
        st.isDownloading = true;
        missionPtr = st.mission.get();
    }

    int droneId = idx + 1;
    missionPtr->download_mission_async(
        [idx, droneId](MissionRaw::Result result, std::vector<MissionRaw::MissionItem> items) {
            QVariantList newRows;
            if (result == MissionRaw::Result::Success) {
                int wpNum = 1;
                for (const auto &item : items) {
                    if (item.x == 0 && item.y == 0)
                        continue;

                    double lat = static_cast<double>(item.x) * 1e-7;
                    double lon = static_cast<double>(item.y) * 1e-7;
                    if (lat < -90.0 || lat > 90.0 || lon < -180.0 || lon > 180.0)
                        continue;
                    QVariantMap row;
                    row.insert(QStringLiteral("name"), QStringLiteral("WP %1").arg(wpNum++));
                    row.insert(QStringLiteral("coordinates"),
                               QStringLiteral("%1, %2")
                                   .arg(lat, 0, 'f', 6)
                                   .arg(lon, 0, 'f', 6));
                    newRows.append(row);
                }
            } else {
                qWarning() << "[Waypt] Failed to download mission for drone" << droneId
                           << ":" << static_cast<int>(result);
            }

            bool shouldUpdateUi = false;
            {
                std::lock_guard<std::mutex> lock(g_mutex);
                auto &st = g_states[idx];
                st.isDownloading = false;
                if (result == MissionRaw::Result::Success)
                    st.rows = newRows;
                shouldUpdateUi = (droneId == g_activeDroneId);
            }

            if (shouldUpdateUi && result == MissionRaw::Result::Success)
                pushRowsToUi(newRows);
        });
}

} // namespace

void attachSubDisplayWaypt(QObject *window, std::shared_ptr<System> system, int droneId)
{
    if (!window || !system)
        return;

    int idx = drone_id_to_index(droneId);
    if (idx < 0)
        return;

    {
        std::lock_guard<std::mutex> lock(g_mutex);
        if (!g_wayptView)
            g_wayptView = window->findChild<QObject *>(QStringLiteral("wayptListView"));

        auto &st = g_states[idx];
        st.system = system;
        st.mission = std::make_unique<MissionRaw>(system);
        st.isConnected = true;
        st.isDownloading = false;
    }

    startMissionDownload(idx);
}

void selectWayptDrone(int droneId)
{
    int idx = drone_id_to_index(droneId);
    if (idx < 0)
        return;

    QVariantList rows;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        g_activeDroneId = droneId;
        rows = g_states[idx].rows;
    }

    pushRowsToUi(rows);
}

void setWayptDroneConnected(int droneId, bool connected)
{
    int idx = drone_id_to_index(droneId);
    if (idx < 0)
        return;

    {
        std::lock_guard<std::mutex> lock(g_mutex);
        g_states[idx].isConnected = connected;
    }

    if (connected)
        startMissionDownload(idx);
}
