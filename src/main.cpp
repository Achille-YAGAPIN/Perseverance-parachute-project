#include "MainWindow.h"

#include <QApplication>
#include <QLoggingCategory>
#include <QLocale>
#include <QTranslator>


int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QTranslator translator;
    const QStringList uiLanguages = QLocale::system().uiLanguages();
    for (const QString &locale : uiLanguages) {
        const QString baseName = "PROJET_PARACHUTE" + QLocale(locale).name();
        if (translator.load(":/translations/" + baseName)) {
            app.installTranslator(&translator);
            break;
        }
    }

    QLoggingCategory::setFilterRules("*.warning=false");

    // Définir l'icône de l'application
    QIcon appIcon(":/resources/icon.png");
    app.setWindowIcon(appIcon);

    MainWindow mainWindow;
    mainWindow.show();

    return app.exec();
}
