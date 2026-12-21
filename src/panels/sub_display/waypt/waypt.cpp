#include <MavOps/waypt/waypt.hpp>
#include <MavOps/waypt/internal.hpp>
#include <MavOps/fleet/fleet.hpp>
#include <mavsdk/plugins/mission_raw/mission_raw.hpp>
#include <QDebug>
#include <QPointer>
#include <QVariantList>
#include <mutex>

using namespace mavsdk;

namespace {

struct WayptDroneState {
    std::shared_ptr<System> system{nullptr};
    std::unique_ptr<MissionRaw> mission{nullptr};
    QVariantList rows{};
    std::vector<Waypt> points{};
    bool isConnected{false};
    bool isDownloading{false};
};

QPointer<QObject> g_wayptView{nullptr};
QPointer<QObject> g_mapWindow{nullptr};
WayptDroneState g_states[DRONE_COUNT]{};
int g_activeDroneId{DRONE_DRISHTI};
std::mutex g_mutex;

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
            std::vector<Waypt> newPoints;
            if (result == MissionRaw::Result::Success) {
                buildMission(items, newRows, newPoints);
            } else {
                qWarning() << "[Waypt] Failed to download mission for drone" << droneId
                           << ":" << static_cast<int>(result);
            }

            bool shouldUpdateUi = false;
            QPointer<QObject> view;
            QPointer<QObject> mapWindow;
            {
                std::lock_guard<std::mutex> lock(g_mutex);
                auto &st = g_states[idx];
                st.isDownloading = false;
                if (result == MissionRaw::Result::Success) {
                    st.rows = newRows;
                    st.points = newPoints;
                }
                shouldUpdateUi = (droneId == g_activeDroneId);
                view = g_wayptView;
                mapWindow = g_mapWindow;
            }

            if (shouldUpdateUi && result == MissionRaw::Result::Success) {
                showRowsInTab(view, newRows);
                showMissionOnMap(mapWindow, newPoints);
            }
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
        if (!g_mapWindow)
            g_mapWindow = window;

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
    std::vector<Waypt> points;
    QPointer<QObject> view;
    QPointer<QObject> mapWindow;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        g_activeDroneId = droneId;
        rows = g_states[idx].rows;
        points = g_states[idx].points;
        view = g_wayptView;
        mapWindow = g_mapWindow;
    }

    showRowsInTab(view, rows);
    showMissionOnMap(mapWindow, points);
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
