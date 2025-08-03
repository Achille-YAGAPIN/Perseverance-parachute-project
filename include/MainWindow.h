#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QApplication>
#include <QTranslator>
#include <QMenu>
#include <QAction>
#include <QMenuBar>
#include <QMessageBox>
#include <QColorDialog>
#include <QFileDialog>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonValue>
#include "ParachuteWidget.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    private slots:
    
    // "Fichier"  
    void onOpen();
    void onSave();
    void onQuit();

    // "Affichage"
    void onColorChanged();
    void onRandomColor(bool checked);
    void onToggleAnimation(bool checked);

    // "Options"
    void onFrenchSelected();
    void onEnglishSelected();
    void onSpanishSelected();

    // "Aide"
    void onAbout();

private:
    ParachuteWidget *widget;

    void createMenuBar();

    // Menus principaux
    QMenu *fileMenu;
    QMenu *displayMenu;
    QMenu *settingsMenu;
    QMenu *helpMenu;

    // Actions pour le menu "Fichier"
    QAction *openAction;
    QAction *saveAction;
    QAction *quitAction;

    // Actions pour le menu "Affichage"
    QAction *changeColorAction;
    QAction *randomColorAction;
    QAction *animationAction;

    // Sous-menu pour le menu "Options" (Langues)
    QMenu *languageMenu;
    // Actions pour le sous-menu Langues
    QAction *frenchAction;
    QAction *englishAction;
    QAction *spanishAction;

    // Action pour le menu "Aide"
    QAction *aboutAction;

    QTranslator translator;
    void updateUI();
};

#endif // MAINWINDOW_H
