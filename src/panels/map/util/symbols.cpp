// Map symbols: barrier tape fence line (red and orange stripes) and unnumbered fence points
#include <MavOps/map/util/symbols.hpp>

#include "DashGeometricEffect.h"
#include "MultilayerPolygonSymbol.h"
#include "SimpleLineSymbol.h"
#include "SimpleMarkerSymbol.h"
#include "SolidStrokeSymbolLayer.h"
#include "SymbolTypes.h"

#include <QColor>
#include <QList>

using namespace Esri::ArcGISRuntime;

const QColor kBarrierRed("#E53935");
const QColor kBarrierWhite("#FFFFFF");
const QColor kWaypointRed("#B53935");

Symbol *fenceOutlineSymbol(QObject *parent)
{
    const double lineWidth = 4.0;
    const double stripeLength = 12.0;

    auto *dashEffect = new DashGeometricEffect(QList<double>{ stripeLength, stripeLength }, parent);

    auto *redStroke = new SolidStrokeSymbolLayer(lineWidth, kBarrierRed, parent);
    redStroke->setCapStyle(StrokeSymbolLayerCapStyle::Butt);

    auto *orangeStroke = new SolidStrokeSymbolLayer(lineWidth, kBarrierWhite, { dashEffect }, parent);
    orangeStroke->setCapStyle(StrokeSymbolLayerCapStyle::Butt);

    return new MultilayerPolygonSymbol(QList<SymbolLayer*>{ redStroke, orangeStroke }, parent);
}

Symbol *fencePointSymbol(QObject *parent)
{
    auto *circle = new SimpleMarkerSymbol(SimpleMarkerSymbolStyle::Circle, kWaypointRed, 10, parent);
    auto *outline = new SimpleLineSymbol(SimpleLineSymbolStyle::Solid, Qt::white, 1.5, circle);
    circle->setOutline(outline);
    return circle;
}

Symbol *fencePointSymbol(int number, QObject *parent)
{
    Q_UNUSED(number);
    return fencePointSymbol(parent);
}
