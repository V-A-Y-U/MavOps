// Map symbols: barrier tape fence outline (red and orange stripes) and fence points.
#pragma once

class QObject;

namespace Esri::ArcGISRuntime {
class Symbol;
}

Esri::ArcGISRuntime::Symbol *fenceOutlineSymbol(QObject *parent);
Esri::ArcGISRuntime::Symbol *fencePointSymbol(QObject *parent);
Esri::ArcGISRuntime::Symbol *fencePointSymbol(int number, QObject *parent);
