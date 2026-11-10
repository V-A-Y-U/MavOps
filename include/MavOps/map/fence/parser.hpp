#pragma once

#include <vector>

struct Waypt {
    double lat_deg{0.0};
    double lon_deg{0.0};
    float rel_alt{0.0f};

    bool is_hold{false};
    float hold_time{0.0f};
};

enum class Shapes {
    Polygon,
    LineString,
    Rectangle
};

std::vector<Waypt> parse_kml(const char* file_path, const Shapes shape = Shapes::Polygon);
