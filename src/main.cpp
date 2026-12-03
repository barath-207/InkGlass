#include "instance.h"
#include "overlaywindow.h"
#include <QApplication>
#include <QCommandLineParser>
#include <QDebug>

int main(int argc, char **argv) {
    QApplication app(argc, argv);
    QCoreApplication::setApplicationName("InkGlass");
    QCoreApplication::setApplicationVersion("0.1.0");
    QCoreApplication::setOrganizationName("barath-207");

    QCommandLineParser parser;
    parser.setApplicationDescription("Temporary transparent desktop annotation overlay");
    parser.addHelpOption();
    parser.addVersionOption();
    QCommandLineOption toggleOption("toggle", "Toggle the running InkGlass overlay.");
    parser.addOption(toggleOption);
    parser.process(app);

    Instance instance;
    if (!instance.acquire()) {
        if (parser.isSet(toggleOption)) instance.sendToggle();
        return 0;
    }

    OverlayWindow window;
    QObject::connect(&instance, &Instance::toggleRequested, &window, &OverlayWindow::toggle);
    window.showOverlay();
    return app.exec();
}
