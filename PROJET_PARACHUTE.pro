
TEMPLATE  = app
CONFIG  += warn_on
CONFIG  += c++11
QT += core gui widgets
INCLUDEPATH += ./include
DEPENDPATH += ./include

TARGET  = main

SOURCES += \
    src/main.cpp \
    src/ParachuteView.cpp \
    src/RectangleView.cpp \
    src/ParachuteModel.cpp \
    src/ParachuteWidget.cpp \
    src/MainWindow.cpp

HEADERS += \
    include/ParachuteView.h \
    include/RectangleView.h \
    include/ParachuteModel.h \
    include/ParachuteWidget.h \
    include/MainWindow.h

TRANSLATIONS += \
    translations/PROJET_PARACHUTE_fr_FR.ts \
    translations/PROJET_PARACHUTE_en_US.ts \
    translations/PROJET_PARACHUTE_es_ES.ts

RESOURCES += \
    resources.qrc

MOC_DIR  = moc
OBJECTS_DIR  = obj

