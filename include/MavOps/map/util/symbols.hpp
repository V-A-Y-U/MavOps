#pragma once

class QObject;

namespace Esri::ArcGISRuntime {
class Symbol;
}

Esri::ArcGISRuntime::Symbol *fenceOutlineSymbol(QObject *parent);
Esri::ArcGISRuntime::Symbol *fencePointSymbol(QObject *parent);
Esri::ArcGISRuntime::Symbol *fencePointSymbol(int number, QObject *parent);

class QString;

Esri::ArcGISRuntime::Symbol *waypointSymbol(QObject *parent);
Esri::ArcGISRuntime::Symbol *waypointLabelSymbol(const QString &text, QObject *parent);
Esri::ArcGISRuntime::Symbol *flightPathSymbol(QObject *parent);
Esri::ArcGISRuntime::Symbol *survivorSymbol(QObject *parent);
Esri::ArcGISRuntime::Symbol *survivorLabelSymbol(const QString &text, QObject *parent);
Esri::ArcGISRuntime::Symbol *droneSymbol(bool isActive, QObject *parent);
Esri::ArcGISRuntime::Symbol *droneTrailSymbol(QObject *parent);
