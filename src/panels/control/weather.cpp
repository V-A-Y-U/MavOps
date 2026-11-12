#include <MavOps/control/weather.hpp>

#include <cmath>
#include <iostream>
#include <QCoreApplication>
#include <QDebug>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QMetaObject>
#include <QVariant>

namespace {

constexpr double kEarthRadiusKm = 6371.0;
constexpr double kDegToRad = 3.14159265358979323846 / 180.0;

std::vector<Airport> s_airports;
bool s_airports_loaded = false;

void ensure_airports_loaded()
{
    if (s_airports_loaded)
        return;

    const QStringList candidatePaths = {
        QStringLiteral(":/qt/qml/frontend/assets/airports.json"),
        QStringLiteral("assets/airports.json"),
        QCoreApplication::applicationDirPath() + QStringLiteral("/assets/airports.json"),
        QCoreApplication::applicationDirPath() + QStringLiteral("/../assets/airports.json")
    };

    for (const auto &path : candidatePaths) {
        QFile file(path);
        if (file.open(QIODevice::ReadOnly)) {
            QJsonParseError parseError{};
            const QJsonDocument doc = QJsonDocument::fromJson(file.readAll(), &parseError);
            if (!doc.isNull() && doc.isArray()) {
                const QJsonArray arr = doc.array();
                s_airports.clear();
                s_airports.reserve(arr.size());
                for (const auto &val : arr) {
                    const QJsonObject obj = val.toObject();
                    Airport a;
                    a.icao = obj[QStringLiteral("icao")].toString().toStdString();
                    a.name = obj[QStringLiteral("name")].toString().toStdString();
                    a.city = obj[QStringLiteral("city")].toString().toStdString();
                    a.lat_deg = obj[QStringLiteral("lat")].toDouble();
                    a.lon_deg = obj[QStringLiteral("lon")].toDouble();
                    s_airports.push_back(std::move(a));
                }
                s_airports_loaded = true;
                std::cout << "[Weather] Loaded " << s_airports.size() << " airports from "
                          << path.toStdString() << "\n";
                break;
            } else {
                qWarning() << "[Weather] JSON parse error in" << path << ":" << parseError.errorString();
            }
        }
    }

    if (!s_airports_loaded) {
        qWarning() << "[Weather] Failed to load airports dataset from assets/airports.json";
    }
}

} // namespace

bool load_airports_from_asset()
{
    ensure_airports_loaded();
    return s_airports_loaded;
}

const std::vector<Airport> &get_indian_international_airports()
{
    ensure_airports_loaded();
    return s_airports;
}

double haversine_distance_km(double lat1_deg, double lon1_deg, double lat2_deg, double lon2_deg)
{
    const double phi1 = lat1_deg * kDegToRad;
    const double phi2 = lat2_deg * kDegToRad;
    const double dphi = (lat2_deg - lat1_deg) * kDegToRad;
    const double dlambda = (lon2_deg - lon1_deg) * kDegToRad;

    const double sin_half_dphi = std::sin(dphi * 0.5);
    const double sin_half_dlambda = std::sin(dlambda * 0.5);

    double a = sin_half_dphi * sin_half_dphi +
               std::cos(phi1) * std::cos(phi2) * sin_half_dlambda * sin_half_dlambda;

    if (a > 1.0) a = 1.0;
    if (a < 0.0) a = 0.0;

    const double c = 2.0 * std::atan2(std::sqrt(a), std::sqrt(1.0 - a));
    return kEarthRadiusKm * c;
}

Airport find_closest_international_airport(double lat_deg, double lon_deg)
{
    const auto &airports = get_indian_international_airports();
    if (airports.empty())
        return {"VECC", "Netaji Subhas Chandra Bose International Airport", "Kolkata", 22.6539, 88.4467};

    size_t closest_index = 0;
    double min_distance = haversine_distance_km(lat_deg, lon_deg, airports[0].lat_deg, airports[0].lon_deg);

    for (size_t i = 1; i < airports.size(); ++i) {
        const double dist = haversine_distance_km(lat_deg, lon_deg, airports[i].lat_deg, airports[i].lon_deg);
        if (dist < min_distance) {
            min_distance = dist;
            closest_index = i;
        }
    }

    return airports[closest_index];
}

std::string find_closest_airport_icao(double lat_deg, double lon_deg)
{
    return find_closest_international_airport(lat_deg, lon_deg).icao;
}

QObject *find_weather_panel(QObject *root)
{
    if (!root)
        return nullptr;

    if (root->objectName() == QLatin1String("weatherPanel"))
        return root;

    QObject *target = root->findChild<QObject *>("weatherPanel");
    if (target)
        return target;

    const auto children = root->findChildren<QObject *>();
    for (auto *child : children) {
        if (child->objectName() == QLatin1String("weatherPanel") ||
            child->property("weatherApiUrl").isValid()) {
            return child;
        }
    }

    return nullptr;
}

bool init_weather_service(QObject *window, const std::vector<Waypt> &fence_waypoints)
{
    if (!window) {
        qWarning() << "[Weather] Root window is null.";
        return false;
    }

    if (fence_waypoints.empty()) {
        qWarning() << "[Weather] No fence waypoints available to calculate closest airport.";
        return false;
    }

    ensure_airports_loaded();

    // Take the first waypoint from the fence
    const Waypt &first_wp = fence_waypoints.front();
    const Airport closest = find_closest_international_airport(first_wp.lat_deg, first_wp.lon_deg);
    const double dist_km = haversine_distance_km(first_wp.lat_deg, first_wp.lon_deg, closest.lat_deg, closest.lon_deg);

    std::cout << "[Weather] Opening: First fence waypoint at ("
              << first_wp.lat_deg << ", " << first_wp.lon_deg
              << ") -> Closest Indian international airport: " << closest.name
              << " (" << closest.icao << ") in " << closest.city
              << ", distance: " << dist_km << " km\n";

    QObject *weatherPanel = find_weather_panel(window);
    if (!weatherPanel) {
        qWarning() << "[Weather] Weather panel not found in root window.";
        return false;
    }

    // Set closest ICAO code and metadata on the WeatherPanel QML object
    weatherPanel->setProperty("icaoCode", QString::fromStdString(closest.icao));
    weatherPanel->setProperty("airportName", QString::fromStdString(closest.name));
    weatherPanel->setProperty("airportDistanceKm", dist_km);

    // Fetch initial weather for the closest airport
    QMetaObject::invokeMethod(weatherPanel, "fetchWeather", Qt::QueuedConnection);

    return true;
}
