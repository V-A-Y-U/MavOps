// Map utils: finds the map view, converts KML waypoints to map points, and gives the fence its own drawing layer.
#pragma once

#include <QString>

class QObject;
struct Waypt;

namespace Esri::ArcGISRuntime {
class GraphicsOverlay;
class MapQuickView;
class Point;
}

inline const QString kFenceOverlay = "fence";

Esri::ArcGISRuntime::MapQuickView *findMapView(QObject *window);
Esri::ArcGISRuntime::Point toMapPoint(const Waypt &waypt);
Esri::ArcGISRuntime::GraphicsOverlay *mapOverlay(Esri::ArcGISRuntime::MapQuickView *view, const QString &overlayId);
