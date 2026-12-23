// Mission conversion: keeps only mission items with a valid position and numbers them WP 1..N,
// producing the Waypoints tab rows and the matching map points in the same order.
#include <MavOps/waypt/internal.hpp>

#include <QString>
#include <QVariantMap>

void buildMission(const std::vector<MissionRaw::MissionItem> &items, QVariantList &rows,
                  std::vector<Waypt> &points)
{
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
                   QStringLiteral("%1, %2").arg(lat, 0, 'f', 6).arg(lon, 0, 'f', 6));
        row.insert(QStringLiteral("seq"), static_cast<int>(item.seq));
        rows.append(row);

        Waypt point;
        point.lat_deg = lat;
        point.lon_deg = lon;
        points.push_back(point);
    }
}
