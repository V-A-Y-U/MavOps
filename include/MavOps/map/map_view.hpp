// Offline map: builds the map from the tile packages and hands it to the map view.
#pragma once

#include <QString>

class QObject;

namespace Esri::ArcGISRuntime {
class Map;
class MapQuickView;
}

Esri::ArcGISRuntime::Map *createOfflineMap(const QString &mapsDir, QObject *parent);
bool attachOfflineMap(QObject *window, const QString &mapsDir);
