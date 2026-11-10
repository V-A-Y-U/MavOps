// Map symbols: orange fence line and numbered orange fence points
#include <MavOps/map/util/map_symbols.hpp>

#include "CompositeSymbol.h"
#include "SimpleFillSymbol.h"
#include "SimpleLineSymbol.h"
#include "SimpleMarkerSymbol.h"
#include "SymbolTypes.h"
#include "TextSymbol.h"

#include <QColor>

using namespace Esri::ArcGISRuntime;

namespace {

const QColor kFenceOrange("#FFA500");
const QColor kWaypointOrange("#BE781C");

}

Symbol *fenceOutlineSymbol(QObject *parent)
{
    auto *outline = new SimpleLineSymbol(SimpleLineSymbolStyle::Solid, kFenceOrange, 2, parent);
    return new SimpleFillSymbol(SimpleFillSymbolStyle::Null, Qt::transparent, outline, parent);
}

Symbol *fencePointSymbol(int number, QObject *parent)
{
    auto *circle = new SimpleMarkerSymbol(SimpleMarkerSymbolStyle::Circle, kWaypointOrange, 20, parent);
    auto *label = new TextSymbol(QString::number(number), Qt::white, 11,
                                 HorizontalAlignment::Center, VerticalAlignment::Middle, parent);
    label->setFontWeight(FontWeight::Bold);
    return new CompositeSymbol({circle, label}, parent);
}
