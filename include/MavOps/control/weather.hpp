#pragma once

#include <MavOps/map/fence/parser.hpp>
#include <string>
#include <vector>

class QObject;

struct Airport {
    std::string icao;
    std::string name;
    std::string city;
    double lat_deg{0.0};
    double lon_deg{0.0};
};

// Returns reference to the list of international airports loaded from assets/airports.json.
const std::vector<Airport> &get_indian_international_airports();

// Loads airports dataset from assets/airports.json (or Qt resource path).
bool load_airports_from_asset();

// Computes the great-circle Haversine distance in kilometers between two lat/lon coordinates in degrees.
double haversine_distance_km(double lat1_deg, double lon1_deg, double lat2_deg, double lon2_deg);

// Finds the closest airport among the international airports of India to the given waypoint coordinates.
Airport find_closest_international_airport(double lat_deg, double lon_deg);

// Finds the ICAO code of the closest international airport to the given coordinates.
std::string find_closest_airport_icao(double lat_deg, double lon_deg);

// Finds the WeatherPanel QObject in the window/root hierarchy.
QObject *find_weather_panel(QObject *root);

// Initializes the weather service during opening: takes the first waypoint from the fence,
// finds the closest airport and its ICAO code, updates the weather panel, and fetches weather.
bool init_weather_service(QObject *window, const std::vector<Waypt> &fence_waypoints);
