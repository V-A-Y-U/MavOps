// Mission on the map: numbered circles at each waypoint and a dashed loop WP1 -> ... -> WPN -> WP1.
#include <MavOps/waypt/internal.hpp>
#include <MavOps/map/geotag/geotag.hpp>

#include <string>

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
