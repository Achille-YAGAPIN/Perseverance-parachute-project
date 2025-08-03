#include "ParachuteModel.h"
#include <QMovie>

ParachuteModel::ParachuteModel(const QString& message, int bits, int sectors, int tracks, QObject* parent)
    : QObject(parent), message(message), bits(bits), sectors(sectors), tracks(tracks) {
    backgroundAnimation = new QMovie(this);
    backgroundAnimation->setCacheMode(QMovie::CacheAll);
    encodeMessage();
}

void ParachuteModel::setMessage(const QString& msg) {
    message = msg;
    if (randomColor) {
        const int oldLast1Bit = getTotal1Bit();
        encodeMessage();
        const int newLast1Bit = getTotal1Bit();
        updateRandomColors(newLast1Bit - oldLast1Bit);
    } else {
        encodeMessage();
    }
}


void ParachuteModel::setBits(int b) {
    if (bits != b) {
        bits = b;
        encodeMessage();
    }
}

void ParachuteModel::setSectors(int s) {
    if (sectors != s) {
        sectors = s;
        encodeMessage();
        emit sectorsChanged(sectors);
    }
}

void ParachuteModel::setTracks(int t) {
    if (tracks != t) {
        tracks = t;
        encodeMessage();
        emit tracksChanged(tracks);
    }
}

void ParachuteModel::setAutoSectors(bool auto_s) {
    autoSectors = auto_s;
}

void ParachuteModel::setAutoTracks(bool auto_t) {
    autoTracks = auto_t;
}

std::vector<int> ParachuteModel::getBinaryEncoding() const {
    return binaryData;
}

int ParachuteModel::getBit(int index) const {
    return (index >= 0 && index < binaryData.size()) ? binaryData[index] : 0;
}

int ParachuteModel::getLast1Bit() const {
    for (int i = binaryData.size() - 1; i >= 0; --i) {
        if (binaryData[i] == 1) return i;
    }
    return -1;
}

int ParachuteModel::getTotal1Bit() const {
    int total = 0;
    for (int i = 0; i < binaryData.size(); ++i) {
        if (binaryData[i] == 1) total++;
    }
    return total;
}

int ParachuteModel::getBits() const {
    return bits;
}

int ParachuteModel::getSectors() const {
    return sectors;
}

int ParachuteModel::getTracks() const {
    return tracks;
}

void ParachuteModel::encodeMessage() {
    binaryData.clear();

    // Convertir le message en binaire (n bits par caractère avec décalage)
    for (QChar c : message) {
        int ascii = c.toLatin1() - 64; // Décalage ASCII
        for (int i = bits-1; i >= 0; --i) {
            binaryData.push_back((ascii >> i) & 1);
        }
    }

    // Calcul du nombre total de cellules à afficher
    int totalCells;
    int last1Bit = getLast1Bit();

    if (last1Bit != -1) {

        if (autoSectors) {
            // Si le message est trop grand pour tenir dans le parachute...
            if (binaryData.size() > totalCells) {
                sectors = last1Bit / tracks + 1;
            
            // Si le message est trop trop petit pour tenir dans le parachute...
            } else {
                sectors = (binaryData.size() + tracks - 1) / tracks;
            }
            sectors = (sectors < 3) ? 3 : sectors;
        }

        if (autoTracks) {
            // Si le message est trop grand pour tenir dans le parachute...
            if (binaryData.size() > totalCells) {
                tracks = last1Bit / sectors + 1;
            
            // Si le message est trop trop petit pour tenir dans le parachute...
            } else {
                tracks = (binaryData.size() + sectors - 1) / sectors;
            }
        }   
    }
    totalCells = sectors * tracks;

    // Compléter avec des 0 si nécessaire pour remplir tout le parachute
    while (binaryData.size() < totalCells) {
        binaryData.push_back(0);
    }
}

void ParachuteModel::setBit1Color(const QColor &color) {
    bit1Color = color;
}

void ParachuteModel::setBit0Color(const QColor &color) {
    bit0Color = color;
}

QColor ParachuteModel::getBit1Color() const {
    return bit1Color;
}

QColor ParachuteModel::getBit0Color() const {
    return bit0Color;
}

void ParachuteModel::setRandomColor(bool rColor) {
    rColor ? generateRandomColors() : emptyRandomColors();
    randomColor = rColor;
}

bool ParachuteModel::getRandomColor() const {
    return randomColor;
}


QColor ParachuteModel::getRandomColors(int index) const {
    return randomColorsVector[index];
}


void ParachuteModel::generateRandomColors() {
    qsrand(static_cast<uint>(QTime::currentTime().msec()));
    randomColorsVector.clear();
    for (int i = 0; i < getTotal1Bit(); ++i) {
        randomColorsVector.push_back(QColor::fromRgb(qrand() % 256, qrand() % 256, qrand() % 256));
    }
}

void ParachuteModel::updateRandomColors(int diff) {
    if (diff > 0) {
        for (int i = 0; i < diff; ++i) {
            randomColorsVector.push_back(QColor::fromRgb(qrand() % 256, qrand() % 256, qrand() % 256));
        }
    } else {
        for (int i = 0; i < -diff; ++i) {
            randomColorsVector.pop_back();
        }
    }
}

void ParachuteModel::emptyRandomColors() {
    randomColorsVector.clear();
}

void ParachuteModel::setAnimatedBackground(bool enabled) {
    if (animatedBackgroundEnabled != enabled) {
        animatedBackgroundEnabled = enabled;
        if (enabled) {
            if (!backgroundAnimation->isValid()) {
                backgroundAnimation->setFileName(":/resources/background.gif");
                if (!backgroundAnimation->isValid()) { // Vérification ajoutée
                    qDebug() << "Failed to load GIF!";
                    return;
                }
            }
            backgroundAnimation->start();
        } else {
            backgroundAnimation->stop();
        }
    }
}

bool ParachuteModel::isAnimatedBackgroundEnabled() const {
    return animatedBackgroundEnabled;
}

QMovie* ParachuteModel::getBackgroundAnimation() const {
    return backgroundAnimation;
}
