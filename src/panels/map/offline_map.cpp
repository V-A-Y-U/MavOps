// Offline map: stacks satellite, roads and places, sets the start view and the pan/zoom limits.
#include "offline_map.hpp"

#include "ArcGISTiledLayer.h"
#include "Basemap.h"
#include "Envelope.h"
#include "Error.h"
#include "LayerListModel.h"
#include "Map.h"
#include "MapQuickView.h"
#include "Point.h"
#include "SpatialReference.h"
#include "TileCache.h"
#include "Viewpoint.h"

#include <QDebug>

using namespace Esri::ArcGISRuntime;

namespace {

const double kScaleZoom15 = 18055.954822;
const double kScaleZoom19 = 1128.497176;
const double kHidePlacesBelowScale = 3000.0;

ArcGISTiledLayer *loadTilePackage(const QString &path, QObject *parent)
{
    ArcGISTiledLayer *layer = new ArcGISTiledLayer(new TileCache(path, parent), parent);
    QObject::connect(layer, &ArcGISTiledLayer::doneLoading, layer, [path](const Error &error) {
        if (error.isEmpty())
            qInfo().noquote() << "Map file loaded:" << path;
        else
            qWarning().noquote() << "Map file failed:" << path << "-" << error.message() << error.additionalMessage();
    });
    return layer;
}

}

Map *createOfflineMap(const QString &mapsDir, QObject *parent)
{
    ArcGISTiledLayer *imagery = loadTilePackage(mapsDir + "/saltlake_imagery.tpk", parent);
    ArcGISTiledLayer *roads = loadTilePackage(mapsDir + "/saltlake_roads.tpk", parent);
    ArcGISTiledLayer *places = loadTilePackage(mapsDir + "/saltlake_places.tpk", parent);

    places->setMaxScale(kHidePlacesBelowScale);

    Map *map = new Map(new Basemap(imagery, parent), parent);
    map->operationalLayers()->append(roads);
    map->operationalLayers()->append(places);

    map->setMaxScale(kScaleZoom19);
    map->setMaxExtent(Envelope(88.38, 22.55, 88.455, 22.61, SpatialReference::wgs84()));
    map->setInitialViewpoint(Viewpoint(Point(88.4175, 22.58, SpatialReference::wgs84()), kScaleZoom15));

    return map;
}

bool attachOfflineMap(QObject *window, const QString &mapsDir)
{
    MapQuickView *view = window->findChild<MapQuickView *>("mapView");
    if (!view)
        return false;

    view->setAttributionTextVisible(false);
    view->setMap(createOfflineMap(mapsDir, view));
    return true;
}
