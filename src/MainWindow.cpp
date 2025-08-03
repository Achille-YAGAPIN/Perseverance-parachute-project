#include "MainWindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent) {
    createMenuBar();

    // Création du widget composite (contenant les contrôles et la zone de dessin)
    widget = new ParachuteWidget(this);

    // Le widget composite devient le widget central
    setCentralWidget(widget);

    resize(800, 600);
    setWindowTitle(tr("Parachute de Perseverance"));
}

MainWindow::~MainWindow() {
    delete widget;
}

void MainWindow::createMenuBar() {
    // Création d'une barre de menu

    // Catégorie "Fichier"
    fileMenu = menuBar()->addMenu(tr("Fichier"));

    // Ajouter l'action "Ouvrir"
    openAction = new QAction(tr("Ouvrir"), this);
    connect(openAction, &QAction::triggered, this, &MainWindow::onOpen);
    fileMenu->addAction(openAction);

    // Ajouter l'action "Enregistrer"
    saveAction = new QAction(tr("Enregistrer"), this);
    connect(saveAction, &QAction::triggered, this, &MainWindow::onSave);
    fileMenu->addAction(saveAction);

    // Ajouter l'action "Quitter"
    quitAction = new QAction(tr("Quitter"), this);
    connect(quitAction, &QAction::triggered, this, &MainWindow::onQuit);
    fileMenu->addAction(quitAction);


    // Catégorie "Affichage"
    displayMenu = menuBar()->addMenu(tr("Affichage"));

    // Action pour changer les couleurs des bits
    changeColorAction = new QAction(tr("Changer Couleurs"), this);
    connect(changeColorAction, &QAction::triggered, this, &MainWindow::onColorChanged);
    displayMenu->addAction(changeColorAction);

    // Action pour choisir des couleurs aléatoires
    randomColorAction = new QAction(tr("Couleurs Aléatoires"), this);
    randomColorAction->setCheckable(true);
    randomColorAction->setChecked(false);
    changeColorAction->setEnabled(true);
    connect(randomColorAction, &QAction::toggled, this, &MainWindow::onRandomColor);
    displayMenu->addAction(randomColorAction);

    //Action pour animer le fond
    animationAction = new QAction(tr("Fond Animé"), this);
    animationAction->setCheckable(true);
    animationAction->setChecked(false);
    displayMenu->addAction(animationAction);
    connect(animationAction, &QAction::toggled, this, &MainWindow::onToggleAnimation);

    // Catégorie "Options"
    settingsMenu = menuBar()->addMenu(tr("Options"));

    // Sous-menu pour changer la langue
    languageMenu = new QMenu(tr("Changer Langue"), this);

    // Ajouter des actions pour les langues
    frenchAction = new QAction(tr("Français"), this);
    englishAction = new QAction(tr("Anglais"), this);
    spanishAction = new QAction(tr("Espagnol"), this);

    // Connecter les actions aux slots correspondants
    connect(frenchAction, &QAction::triggered, this, &MainWindow::onFrenchSelected);
    connect(englishAction, &QAction::triggered, this, &MainWindow::onEnglishSelected);
    connect(spanishAction, &QAction::triggered, this, &MainWindow::onSpanishSelected);

    // Ajouter les actions au sous-menu
    languageMenu->addAction(frenchAction);
    languageMenu->addAction(englishAction);
    languageMenu->addAction(spanishAction);

    // Ajouter le sous-menu à "Options"
    settingsMenu->addMenu(languageMenu);



    // Catégorie "Aide"
    helpMenu = menuBar()->addMenu(tr("Aide"));

    // Ajouter l'action "À Propos"
    aboutAction = new QAction(tr("À Propos"), this);
    connect(aboutAction, &QAction::triggered, this, &MainWindow::onAbout);
    helpMenu->addAction(aboutAction);
}



// Catégorie "Fichier" 

void MainWindow::onOpen() {
    QString fileName = QFileDialog::getOpenFileName(
        this, 
        tr("Ouvrir un fichier"), 
        "", 
        tr("Fichiers Parachute (*.para);;Tous les fichiers (*)")
    );
    
    if (fileName.isEmpty()) return;

    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly)) {
        QMessageBox::warning(this, tr("Erreur"), tr("Impossible d'ouvrir le fichier."));
        return;
    }

    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    if (doc.isNull()) {
        QMessageBox::warning(this, tr("Erreur"), tr("Format de fichier invalide."));
        return;
    }

    QJsonObject json = doc.object();

    // Validation des champs obligatoires
    if (!json.contains("message") || !json.contains("bits") || !json.contains("sectors") || !json.contains("tracks") ||
        !json.contains("autoSectors") || !json.contains("autoTracks") ||
        !json.contains("bit1Color") || !json.contains("bit0Color") ||
        !json.contains("randomColors") || !json.contains("animation")) {
        QMessageBox::warning(this, tr("Erreur"), tr("Fichier corrompu."));
        return;
    }

    // Extraction des valeurs
    QColor bit1Color(json["bit1Color"].toString());
    QColor bit0Color(json["bit0Color"].toString());
    
    if (!bit1Color.isValid() || !bit0Color.isValid()) {
        QMessageBox::warning(this, tr("Erreur"), tr("Couleurs invalides."));
        return;
    }

    // Mise à jour de l'interface
    widget->setMessage(json["message"].toString());
    widget->setBits(json["bits"].toInt());
    widget->setSectors(json["sectors"].toInt());
    widget->setTracks(json["tracks"].toInt());
    widget->setAutoSectors(json["autoSectors"].toBool());
    widget->setAutoTracks(json["autoTracks"].toBool());
    widget->setColors(bit1Color, bit0Color);
    widget->setRandomColors(json["randomColors"].toBool());
    randomColorAction->setChecked(json["randomColors"].toBool());
    widget->setAnimatedBackground(json["animation"].toBool());
    animationAction->setChecked(json["animation"].toBool());
}

void MainWindow::onSave() {
    QString fileName = QFileDialog::getSaveFileName(
        this,
        tr("Enregistrer le fichier"),
        "",
        tr("Fichiers Parachute (*.para);;Tous les fichiers (*)")
    );
    
    if (fileName.isEmpty()) return;

    // Vérifier si le fichier a déjà l'extension .para, sinon l'ajouter
    if (!fileName.endsWith(".para", Qt::CaseInsensitive)) {
        fileName += ".para";
    }

    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly)) {
        QMessageBox::warning(this, tr("Erreur"), tr("Impossible d'écrire dans le fichier."));
        return;
    }

    // Construction de l'objet JSON
    QJsonObject json;
    json["message"] = widget->getMessage();
    json["bits"] = widget->getBits();
    json["sectors"] = widget->getSectors();
    json["tracks"] = widget->getTracks();
    json["autoSectors"] = widget->isAutoSectors();
    json["autoTracks"] = widget->isAutoTracks();
    json["bit1Color"] = widget->getBit1Color().name(QColor::HexArgb);
    json["bit0Color"] = widget->getBit0Color().name(QColor::HexArgb);
    json["randomColors"] = randomColorAction->isChecked();
    json["animation"] = animationAction->isChecked();

    // Écriture dans le fichier
    QJsonDocument doc(json);
    file.write(doc.toJson());
    file.close();
}

void MainWindow::onQuit() {
    close();
}


// Catégorie "Affichage"

void MainWindow::onColorChanged() {
    // Ouvrir une boîte de dialogue pour choisir la couleur des bits actifs
    QColor bit1Color = QColorDialog::getColor(widget->getBit1Color(), this, tr("Choisir couleur pour 1"));
    if (!bit1Color.isValid())
        return;
    // Choisir la couleur des bits inactifs
    QColor bit0Color = QColorDialog::getColor(widget->getBit0Color(), this, tr("Choisir couleur pour 0"));
    if (!bit0Color.isValid())
        return;
    // Mettre à jour les couleurs dans le widget
    widget->setColors(bit1Color, bit0Color);
}

void MainWindow::onRandomColor(bool checked) {
    if (checked) {
        widget->setRandomColors(true);
        changeColorAction->setEnabled(false);
    } else {
        changeColorAction->setEnabled(true);
        widget->setRandomColors(false);
    }
}

void MainWindow::onToggleAnimation(bool checked) {
    widget->setAnimatedBackground(checked);
}


// Catégorie "Options"

void MainWindow::onFrenchSelected() {
    qApp->removeTranslator(&translator);
    const QString baseName = "PROJET_PARACHUTE_fr_FR.qm";
    if (translator.load(":/translations/" + baseName)) {
        qApp->installTranslator(&translator);
        this->updateUI();
        widget->updateUI();
    }
}

void MainWindow::onEnglishSelected() {
    qApp->removeTranslator(&translator);
    const QString baseName = "PROJET_PARACHUTE_en_US.qm";
    if (translator.load(":/translations/" + baseName)) {
        qApp->installTranslator(&translator);
        this->updateUI();
        widget->updateUI();     
    }
}

void MainWindow::onSpanishSelected() {
    qApp->removeTranslator(&translator);
    const QString baseName = "PROJET_PARACHUTE_es_ES.qm";
    if (translator.load(":/translations/" + baseName)) {
        qApp->installTranslator(&translator);
        this->updateUI();
        widget->updateUI();
    }
}


// Catégorie "Aide"

void MainWindow::onAbout() {
    QMessageBox::information(this, tr("À propos"), tr("Parachute de Perseverance\n(c) Jeremy & Achille"));
}



void MainWindow::updateUI() {
    // Retraduire tous les éléments textuels
    setWindowTitle(tr("Parachute de Perseverance"));
    
    // Catégorie "Fichier"
    fileMenu->setTitle(tr("Fichier"));
    openAction->setText(tr("Ouvrir"));
    saveAction->setText(tr("Enregistrer"));
    quitAction->setText(tr("Quitter"));
    
    // Catégorie "Affichage"
    displayMenu->setTitle(tr("Affichage"));
    changeColorAction->setText(tr("Changer Couleurs"));
    randomColorAction->setText(tr("Couleurs Aléatoires"));
    animationAction->setText(tr("Fond Animé"));
    
    // Catégorie "Options"
    settingsMenu->setTitle(tr("Options"));
    languageMenu->setTitle(tr("Changer Langue"));
    frenchAction->setText(tr("Français"));
    englishAction->setText(tr("Anglais"));
    spanishAction->setText(tr("Espagnol"));

    // Catégorie "Aide"
    helpMenu->setTitle(tr("Aide"));
    aboutAction->setText(tr("À Propos"));
}
