#include <MavOps/waypt/waypt.hpp>
#include <MavOps/waypt/internal.hpp>
#include <MavOps/fleet/fleet.hpp>
#include <mavsdk/plugins/mission_raw/mission_raw.hpp>
#include <QDebug>
#include <QMetaObject>
#include <QPointer>
#include <QVariantList>
#include <QVariantMap>
#include <mutex>

using namespace mavsdk;

struct WayptDroneState {
    std::shared_ptr<System> system{nullptr};
    std::unique_ptr<MissionRaw> mission{nullptr};
    MissionRaw::MissionChangedHandle missionChangedHandle{};
    MissionRaw::MissionProgressHandle missionProgressHandle{};
    QVariantList rows{};
    std::vector<Waypt> points{};
    int currentSeq{-1};
    bool isConnected{false};
    bool isDownloading{false};
};

QPointer<QObject> g_wayptView{nullptr};
QPointer<QObject> g_mapWindow{nullptr};
WayptDroneState g_states[DRONE_COUNT]{};
int g_activeDroneId{DRONE_DRISHTI};
std::mutex g_mutex;

int computeNextRowIndex(const QVariantList &rows, int currentSeq)
{
    if (currentSeq < 0 || rows.isEmpty())
        return -1;

    for (int i = 0; i < rows.size(); ++i) {
        const QVariantMap map = rows[i].toMap();
        if (map.value(QStringLiteral("seq"), -1).toInt() >= currentSeq)
            return i;
    }
    return -1;
}

void showHighlightInTab(QPointer<QObject> view, int rowIndex)
{
    if (!view)
        return;

    QMetaObject::invokeMethod(view, [view, rowIndex]() {
        if (view)
            view->setProperty("activeWaypointIndex", rowIndex);
    }, Qt::QueuedConnection);
}

void startMissionDownload(int idx) {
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

                if (result == MissionRaw::Result::Success)
                    st.points = newPoints;
                shouldUpdateUi = (droneId == g_activeDroneId);
                mapWindow = g_mapWindow;
            }

            if (shouldUpdateUi && result == MissionRaw::Result::Success) {
                showMissionOnMap(mapWindow, newPoints);
                    st.points = newPoints;
                }
                shouldUpdateUi = (droneId == g_activeDroneId);
                view = g_wayptView;
                mapWindow = g_mapWindow;
                showRowsInTab(view, newRows);
                showHighlightInTab(view, computeNextRowIndex(newRows, st.currentSeq));
            }

            // if (shouldUpdateUi && result == MissionRaw::Result::Success) {
            //     showMissionOnMap(mapWindow, newPoints);
            // }
        });
}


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
        if (st.mission && st.missionChangedHandle.valid())
            st.mission->unsubscribe_mission_changed(st.missionChangedHandle);
        if (st.mission && st.missionProgressHandle.valid())
            st.mission->unsubscribe_mission_progress(st.missionProgressHandle);
        st.system = system;
        st.mission = std::make_unique<MissionRaw>(system);
        st.isConnected = true;
        st.isDownloading = false;
        st.missionChangedHandle = st.mission->subscribe_mission_changed([idx](bool changed) {
            if (changed)
                startMissionDownload(idx);
        });
        st.missionProgressHandle = st.mission->subscribe_mission_progress(
            [idx, droneId](MissionRaw::MissionProgress progress) {
                bool shouldUpdateUi = false;
                int rowIndex = -1;
                QPointer<QObject> view;
                {
                    std::lock_guard<std::mutex> lock(g_mutex);
                    auto &s = g_states[idx];
                    s.currentSeq = progress.current;
                    rowIndex = computeNextRowIndex(s.rows, s.currentSeq);
                    shouldUpdateUi = (droneId == g_activeDroneId);
                    view = g_wayptView;
                }
                if (shouldUpdateUi)
                    showHighlightInTab(view, rowIndex);
            });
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
    int highlightIdx = -1;
    QPointer<QObject> view;
    QPointer<QObject> mapWindow;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        g_activeDroneId = droneId;
        rows = g_states[idx].rows;
        points = g_states[idx].points;
        highlightIdx = computeNextRowIndex(rows, g_states[idx].currentSeq);
        mapWindow = g_mapWindow;
    }

    // pushRowsToUi(rows);
    view = g_wayptView;
    mapWindow = g_mapWindow;

    showRowsInTab(view, rows);
    showHighlightInTab(view, highlightIdx);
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
