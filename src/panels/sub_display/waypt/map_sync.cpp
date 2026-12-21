<<<<<<< HEAD
// Mission on the map: numbered circles at each waypoint and a dashed loop WP1 -> ... -> WPN -> WP1.
#include <MavOps/waypt/internal.hpp>
#include <MavOps/map/geotag/geotag.hpp>

#include <string>

=======
// Mission display: pushes waypoint rows to the Waypoints tab and draws the same waypoints on the map
// (numbered circles and a dashed loop WP1 -> ... -> WPN -> WP1).
#include <MavOps/waypt/internal.hpp>
#include <MavOps/map/geotag/geotag.hpp>

#include <QMetaObject>
#include <QObject>

#include <string>

void showRowsInTab(QPointer<QObject> view, const QVariantList &rows)
{
    if (!view)
        return;

    QMetaObject::invokeMethod(view, [view, rows]() {
        if (view)
            view->setProperty("waypoints", rows);
    }, Qt::QueuedConnection);
}

>>>>>>> 854cc38f476a96326df9b183df63a78e19c29181
void showMissionOnMap(QObject *window, const std::vector<Waypt> &points)
{
    if (!window)
        return;

    std::vector<std::string> labels;
    labels.reserve(points.size());
    for (size_t i = 0; i < points.size(); ++i)
        labels.push_back(std::to_string(i + 1));

    drawFlightPath(window, points);
    drawWaypoints(window, points);
    labelWaypoints(window, points, labels);
}
