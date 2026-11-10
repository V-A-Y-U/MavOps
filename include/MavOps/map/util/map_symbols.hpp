// Map symbols: QGroundControl-style looks for the fence and its numbered points.
#pragma once

class QObject;

namespace Esri::ArcGISRuntime {
class Symbol;
}

Esri::ArcGISRuntime::Symbol *fenceOutlineSymbol(QObject *parent);
Esri::ArcGISRuntime::Symbol *fencePointSymbol(int number, QObject *parent);
