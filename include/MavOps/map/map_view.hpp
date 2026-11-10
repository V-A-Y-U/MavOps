#pragma once

#include <QString>

class QObject;

namespace Esri::ArcGISRuntime {
class Map;
class MapQuickView;
}

Esri::ArcGISRuntime::Map *createOfflineMap(const QString &mapsDir, QObject *parent);
bool attachOfflineMap(QObject *window, const QString &mapsDir);
