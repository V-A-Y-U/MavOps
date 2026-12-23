#include <MavOps/map/util/symbols.hpp>

#include "DashGeometricEffect.h"
#include "MultilayerPolygonSymbol.h"
#include "PictureMarkerSymbol.h"
#include "SimpleLineSymbol.h"
#include "SimpleMarkerSymbol.h"
#include "SolidStrokeSymbolLayer.h"
#include "SymbolTypes.h"
#include "TextSymbol.h"

#include <QColor>
#include <QImage>
#include <QList>
#include <QPainter>
#include <QPainterPath>
#include <QString>

using namespace Esri::ArcGISRuntime;

const QColor kBarrierRed("#E53935");
const QColor kBarrierWhite("#FFFFFF");
const QColor kWaypointRed("#B53935");
const QColor kPathYellow(255, 214, 0, 204);
const QColor kTrailRedOrange("#FF4500");
const QColor kPathOrange("#A05A00");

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

const QColor kSurvivorGreen("#2BFF8A");
const float kWaypointSize = 22.0f;
const float kSurvivorSize = 20.0f;
const float kDroneWidth = 26.0f;
const float kDroneHeight = 30.0f;

Symbol *waypointSymbol(QObject *parent)
{
    auto *circle = new SimpleMarkerSymbol(SimpleMarkerSymbolStyle::Circle, kPathOrange, kWaypointSize, parent);
    circle->setOutline(new SimpleLineSymbol(SimpleLineSymbolStyle::Solid, Qt::white, 1.5, circle));
    return circle;
}

Symbol *waypointLabelSymbol(const QString &text, QObject *parent)
{
    auto *label = new TextSymbol(text, Qt::white, 10, HorizontalAlignment::Center, VerticalAlignment::Middle, parent);
    label->setFontWeight(FontWeight::Bold);
    return label;
}

Symbol *flightPathSymbol(QObject *parent)
{
    return new SimpleLineSymbol(SimpleLineSymbolStyle::ShortDashDotDot, kPathYellow, 2, parent);
}

Symbol *droneTrailSymbol(QObject *parent)
{
    return new SimpleLineSymbol(SimpleLineSymbolStyle::Solid, kTrailRedOrange, 2, parent);
}

Symbol *survivorSymbol(QObject *parent)
{
    auto *triangle = new SimpleMarkerSymbol(SimpleMarkerSymbolStyle::Triangle, kSurvivorGreen, kSurvivorSize, parent);
    triangle->setOutline(new SimpleLineSymbol(SimpleLineSymbolStyle::Solid, Qt::white, 1.5, triangle));
    triangle->setAngle(180);
    return triangle;
}

Symbol *survivorLabelSymbol(const QString &text, QObject *parent)
{
    auto *label = new TextSymbol(text, Qt::white, 11, HorizontalAlignment::Center, VerticalAlignment::Bottom, parent);
    label->setFontWeight(FontWeight::Bold);
    label->setHaloColor(Qt::black);
    label->setHaloWidth(2);
    label->setOffsetY(kSurvivorSize / 2 + 4);
    return label;
}

Symbol *droneSymbol(bool isActive, QObject *parent)
{
    const int scale = 2;
    QImage image(int(kDroneWidth) * scale, int(kDroneHeight) * scale, QImage::Format_ARGB32_Premultiplied);
    image.fill(Qt::transparent);

    QPainter painter(&image);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.scale(scale, scale);

    QPainterPath arrow;
    arrow.moveTo(kDroneWidth / 2, 2);
    arrow.lineTo(kDroneWidth - 2, kDroneHeight - 2);
    arrow.lineTo(kDroneWidth / 2, kDroneHeight - 9);
    arrow.lineTo(2, kDroneHeight - 2);
    arrow.closeSubpath();

    painter.setPen(QPen(Qt::white, 2, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    painter.setBrush(isActive ? kBarrierRed : QColor("#383C41"));
    painter.drawPath(arrow);
    painter.end();

    auto *symbol = new PictureMarkerSymbol(image, parent);
    symbol->setWidth(kDroneWidth);
    symbol->setHeight(kDroneHeight);
    symbol->setAngleAlignment(SymbolAngleAlignment::Map);
    return symbol;
}
