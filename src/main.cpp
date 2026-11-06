// Starts the app: loads the font and opens the dashboard.
#include <QFont>
#include <QFontDatabase>
#include <QGuiApplication>
#include <QQmlApplicationEngine>

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    int fontId = QFontDatabase::addApplicationFont(
        ":/qt/qml/frontend/assets/fonts/OpenSans-SemiBold.ttf");
    if (fontId != -1) {
        QFont font(QFontDatabase::applicationFontFamilies(fontId).at(0));
        font.setWeight(QFont::DemiBold);
        font.setPixelSize(14);
        app.setFont(font);
    }

    QQmlApplicationEngine engine;

    engine.loadFromModule("frontend", "Dashboard");

    if (engine.rootObjects().isEmpty())
        return -1;

    return app.exec();
}
