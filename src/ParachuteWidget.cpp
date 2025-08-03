#include "ParachuteWidget.h"

ParachuteWidget::ParachuteWidget(QWidget* parent)
    : QWidget(parent)
{
    // Création du modèle avec des valeurs par défaut
    model = new ParachuteModel("ENSICAEN_RULES", 7, 21, 5, this);


    // --- Section pour les views ---

    // Zone de dessin du parachute
    viewParachute = new ParachuteView(model, this);
    viewRectangle = new RectangleView(model, this);

    // Regroupement du label et du textInput dans un layout horizontal
    QHBoxLayout* viewLayout = new QHBoxLayout;
    viewLayout->setSpacing(5);
    viewLayout->setContentsMargins(0, 0, 0, 0);
    viewLayout->addWidget(viewParachute);
    viewLayout->addWidget(viewRectangle);


    // --- Section pour le message ---

    // Label pour "Phrase à encoder :"
    labelPhrase = new QLabel(tr("Phrase à encoder :"), this);
    labelPhrase->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Fixed);
    labelPhrase->setAlignment(Qt::AlignVCenter | Qt::AlignLeft);

    // Barre de saisie pour le message
    textInput = new QLineEdit(this);
    textInput->setPlaceholderText(tr("Entrez un message..."));
    textInput->setText("ENSICAEN_RULES");

    // Regroupement du label et du textInput dans un layout horizontal
    QHBoxLayout* phraseLayout = new QHBoxLayout;
    phraseLayout->setSpacing(5);
    phraseLayout->setContentsMargins(0, 0, 0, 0);
    phraseLayout->addWidget(labelPhrase);
    phraseLayout->addWidget(textInput);


    // --- Section pour les bits ---

    // Label pour "Taille de bits"
    labelBits = new QLabel(tr("Taille de bits"), this);
    labelBits->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Fixed);
    labelBits->setMaximumHeight(15);
    labelBits->setAlignment(Qt::AlignCenter);

    // Slider pour la taille de bits
    sliderBits = new QSlider(Qt::Horizontal, this);
    sliderBits->setRange(7, 10);
    sliderBits->setValue(model->getBits());
    sliderBits->setTickInterval(1);
    sliderBits->setTickPosition(QSlider::TicksBelow);

    // SpinBox pour la taille de bits
    QSpinBox* spinBits = new QSpinBox(this);
    spinBits->setRange(7, 10);
    spinBits->setValue(model->getBits());
    spinBits->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);

    // Synchronisation Slider <-> SpinBox
    connect(sliderBits, &QSlider::valueChanged, spinBits, &QSpinBox::setValue);
    connect(spinBits, QOverload<int>::of(&QSpinBox::valueChanged), sliderBits, &QSlider::setValue);

    // Layout horizontal pour aligner le slider et le spinbox
    QHBoxLayout* bitsControlLayout = new QHBoxLayout;
    bitsControlLayout->addWidget(sliderBits);
    bitsControlLayout->addWidget(spinBits);

    // Layout vertical pour le groupe complet
    QVBoxLayout* bitsLayout = new QVBoxLayout;
    bitsLayout->setSpacing(2);
    bitsLayout->setContentsMargins(0, 0, 0, 0);
    bitsLayout->addWidget(labelBits);
    bitsLayout->addLayout(bitsControlLayout);


    // --- Section pour les secteurs ---

    // Label pour "Nombre de secteurs"
    labelSectors = new QLabel(tr("Nombre de secteurs"), this);
    labelSectors->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Fixed);
    labelSectors->setMaximumHeight(15);
    labelSectors->setAlignment(Qt::AlignCenter);

    // Label pour "Auto :"
    QLabel* labelAutoSectors = new QLabel("Auto :", this);
    labelAutoSectors->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Fixed);
    labelAutoSectors->setAlignment(Qt::AlignVCenter | Qt::AlignLeft);

    // Création de la checkbox pour les secteurs
    checkBoxSectors = new QCheckBox(this);
    checkBoxSectors->setToolTip(tr("Secteurs automatiques"));

    // Slider pour le nombre de secteurs
    sliderSectors = new QSlider(Qt::Horizontal, this);
    sliderSectors->setRange(3, 25);
    sliderSectors->setValue(model->getSectors());
    sliderSectors->setTickInterval(1);
    sliderSectors->setTickPosition(QSlider::TicksBelow);

    // SpinBox pour le nombre de secteurs
    QSpinBox* spinSectors = new QSpinBox(this);
    spinSectors->setRange(3, 25);
    spinSectors->setValue(model->getSectors());
    spinSectors->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);

    // Synchronisation Slider <-> SpinBox
    connect(sliderSectors, &QSlider::valueChanged, spinSectors, &QSpinBox::setValue);
    connect(spinSectors, QOverload<int>::of(&QSpinBox::valueChanged), sliderSectors, &QSlider::setValue);

    // Layout horizontal pour aligner le slider et le spinbox
    QHBoxLayout* sectorsControlLayout = new QHBoxLayout;
    sectorsControlLayout->addWidget(labelAutoSectors);
    sectorsControlLayout->addWidget(checkBoxSectors);
    sectorsControlLayout->addWidget(sliderSectors);
    sectorsControlLayout->addWidget(spinSectors);

    // Layout vertical pour le groupe complet
    QVBoxLayout* sectorsLayout = new QVBoxLayout;
    sectorsLayout->setSpacing(2);
    sectorsLayout->setContentsMargins(0, 0, 0, 0);
    sectorsLayout->addWidget(labelSectors);
    sectorsLayout->addLayout(sectorsControlLayout);

    
    // --- Section pour les pistes ---

    // Label pour "Nombre de pistes"
    labelTracks = new QLabel(tr("Nombre de pistes"), this);
    labelTracks->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Fixed);
    labelTracks->setMaximumHeight(15);
    labelTracks->setAlignment(Qt::AlignCenter);

    // Label pour "Auto :"
    QLabel* labelAutoTracks = new QLabel("Auto :", this);
    labelAutoTracks->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Fixed);
    labelAutoTracks->setAlignment(Qt::AlignVCenter | Qt::AlignLeft);

    // Création de la checkbox pour les pistes
    checkBoxTracks = new QCheckBox(this);
    checkBoxTracks->setToolTip(tr("Pistes automatiques"));

    // Slider pour le nombre de pistes
    sliderTracks = new QSlider(Qt::Horizontal, this);
    sliderTracks->setRange(3, 25);
    sliderTracks->setValue(model->getTracks());
    sliderTracks->setTickInterval(1);
    sliderTracks->setTickPosition(QSlider::TicksBelow);

    // SpinBox pour le nombre de pistes
    QSpinBox* spinTracks = new QSpinBox(this);
    spinTracks->setRange(3, 25);
    spinTracks->setValue(model->getTracks());
    spinTracks->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);

    // Synchronisation Slider <-> SpinBox
    connect(sliderTracks, &QSlider::valueChanged, spinTracks, &QSpinBox::setValue);
    connect(spinTracks, QOverload<int>::of(&QSpinBox::valueChanged), sliderTracks, &QSlider::setValue);

    // Layout horizontal pour aligner le slider et le spinbox
    QHBoxLayout* tracksControlLayout = new QHBoxLayout;
    tracksControlLayout->addWidget(labelAutoTracks);
    tracksControlLayout->addWidget(checkBoxTracks);
    tracksControlLayout->addWidget(sliderTracks);
    tracksControlLayout->addWidget(spinTracks);

    // Layout vertical pour le groupe complet
    QVBoxLayout* tracksLayout = new QVBoxLayout;
    tracksLayout->setSpacing(2);
    tracksLayout->setContentsMargins(0, 0, 0, 0);
    tracksLayout->addWidget(labelTracks);
    tracksLayout->addLayout(tracksControlLayout);


    // Mise en page principale
    QVBoxLayout* mainLayout = new QVBoxLayout;
    mainLayout->addLayout(viewLayout);
    mainLayout->addLayout(phraseLayout);
    mainLayout->addLayout(bitsLayout);
    mainLayout->addLayout(sectorsLayout);
    mainLayout->addLayout(tracksLayout);
    mainLayout->setSpacing(10);
    setLayout(mainLayout);

    // Connexions
    connect(textInput, &QLineEdit::textChanged, this, &ParachuteWidget::onTextChanged);
    connect(sliderBits, SIGNAL(valueChanged(int)), this, SLOT(onBitsChanged(int)));
    connect(sliderSectors, SIGNAL(valueChanged(int)), this, SLOT(onSectorsChanged(int)));
    connect(sliderTracks, SIGNAL(valueChanged(int)), this, SLOT(onTracksChanged(int)));
    connect(checkBoxSectors, &QCheckBox::toggled, this, &ParachuteWidget::onSectorsCheckBoxToggled);
    connect(checkBoxTracks, &QCheckBox::toggled, this, &ParachuteWidget::onTracksCheckBoxToggled);

    // Synchronisation Model -> Slider
    connect(model, &ParachuteModel::sectorsChanged, sliderSectors, &QSlider::valueChanged);
    connect(model, &ParachuteModel::tracksChanged, sliderTracks, &QSlider::valueChanged);
}

ParachuteWidget::~ParachuteWidget() {
    delete model;
    delete viewParachute;
    delete viewRectangle;
    delete textInput;
    delete sliderSectors;
    delete sliderTracks;
}


QString ParachuteWidget::getMessage() const {
    return textInput->text();
}

void ParachuteWidget::setMessage(const QString& message) {
    textInput->setText(message);
}

int ParachuteWidget::getBits() const {
    return sliderBits->value();
}

void ParachuteWidget::setBits(int value) {
    sliderBits->setValue(value);
}

int ParachuteWidget::getSectors() const {
    return sliderSectors->value();
}

int ParachuteWidget::getTracks() const {
    return sliderTracks->value();
}

void ParachuteWidget::setSectors(int value) {
    sliderSectors->setValue(value);
}

void ParachuteWidget::setTracks(int value) {
    sliderTracks->setValue(value);
}

void ParachuteWidget::setAutoSectors(bool checked) {
    checkBoxSectors->setChecked(checked);
}

void ParachuteWidget::setAutoTracks(bool checked) {
    checkBoxTracks->setChecked(checked);
}

bool ParachuteWidget::isAutoSectors() const {
    return checkBoxSectors->isChecked();
}

bool ParachuteWidget::isAutoTracks() const {
    return checkBoxTracks->isChecked();
}


void ParachuteWidget::onTextChanged(const QString &text) {
    model->setMessage(text);
    viewParachute->update();
    viewRectangle->update();
}

void ParachuteWidget::onBitsChanged(int value) {
    model->setBits(value);
    viewParachute->update();
    viewRectangle->update();
}

void ParachuteWidget::onSectorsChanged(int value) {
    model->setSectors(value);
    viewParachute->update();
    viewRectangle->update();
}

void ParachuteWidget::onTracksChanged(int value) {
    model->setTracks(value);
    viewParachute->update();
    viewRectangle->update();
}


void ParachuteWidget::onSectorsCheckBoxToggled(bool checked) {
    if (checked) {
        model->setAutoSectors(true);
        sliderSectors->setEnabled(false);
   } else {
        sliderSectors->setEnabled(true);
        model->setAutoSectors(false);
   }
   viewParachute->update();
   viewRectangle->update();
}


void ParachuteWidget::onTracksCheckBoxToggled(bool checked) {
    if (checked) {
        model->setAutoTracks(true);
        sliderTracks->setEnabled(false);
   } else {
        sliderTracks->setEnabled(true);
        model->setAutoTracks(false);
   }
   viewParachute->update();
   viewRectangle->update();
}


QColor ParachuteWidget::getBit1Color() const {
    return model->getBit1Color();
}

QColor ParachuteWidget::getBit0Color() const {
    return model->getBit0Color();
}

void ParachuteWidget::setColors(const QColor &bit1Color, const QColor &bit0Color) {
    model->setBit1Color(bit1Color);
    model->setBit0Color(bit0Color);
    viewParachute->update();
    viewRectangle->update();
}

bool ParachuteWidget::isRandomColor() const {
    return model->getRandomColor();
}

void ParachuteWidget::setRandomColors(bool checked) {
    if (checked) {
        model->setRandomColor(true);
   } else {
        model->setRandomColor(false);
   }
   viewParachute->update();
   viewRectangle->update();
}

void ParachuteWidget::setAnimatedBackground(bool enabled) {
    model->setAnimatedBackground(enabled);
    viewParachute->update();
}


void ParachuteWidget::updateUI() {
    labelPhrase->setText(tr("Phrase à encoder :"));
    textInput->setPlaceholderText(tr("Entrez un message..."));
    labelBits->setText(tr("Taille de bits"));
    labelSectors->setText(tr("Nombre de secteurs"));
    labelTracks->setText(tr("Nombre de pistes"));
    checkBoxSectors->setToolTip(tr("Pistes automatiques"));
    checkBoxTracks->setToolTip(tr("Pistes automatiques"));
}
