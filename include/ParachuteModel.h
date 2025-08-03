#ifndef PARACHUTEMODEL_H
#define PARACHUTEMODEL_H

#include <QObject>
#include <QString>
#include <QVector>
#include <vector>
#include <QColor>
#include <QTime>
#include <QtGlobal>
#include <QMovie>

class ParachuteModel : public QObject {
    Q_OBJECT
public:
    ParachuteModel(const QString& message, int bits, int sectors, int tracks, QObject* parent = nullptr);
    ~ParachuteModel() = default;

    void setMessage(const QString& message);
    void setBits(int bits);
    void setSectors(int sectors);
    void setTracks(int tracks);
    void setAutoSectors(bool autoSectors);
    void setAutoTracks(bool autoTracks);

    std::vector<int> getBinaryEncoding() const;
    int getBit(int index) const;
    int getLast1Bit() const;
    int getTotal1Bit() const;
    int getBits() const;
    int getSectors() const;
    int getTracks() const;

    void setBit1Color(const QColor &color);
    void setBit0Color(const QColor &color);
    QColor getBit1Color() const;
    QColor getBit0Color() const;
    void setRandomColor(bool randomColor);
    bool getRandomColor() const;
    QColor getRandomColors(int index) const;

    void setAnimatedBackground(bool enabled);
    bool isAnimatedBackgroundEnabled() const;
    QMovie* getBackgroundAnimation() const;


signals:
    void tracksChanged(int newTracks);
    void sectorsChanged(int newSectors);
    void backgroundChanged();

private:
    QString message;
    int bits;
    int sectors;
    int tracks;
    bool autoSectors = false;
    bool autoTracks = false;
    std::vector<int> binaryData;
    void encodeMessage();
    QColor bit1Color = Qt::red;  // couleur pour les bits à 1
    QColor bit0Color = Qt::white; // couleur pour les bits à 0
    bool randomColor = false;
    QVector<QColor> randomColorsVector;

    bool animatedBackgroundEnabled = false; //Ach
    QMovie* backgroundAnimation = nullptr; //Ach

    void generateRandomColors();
    void updateRandomColors(int diff);
    void emptyRandomColors();
};

#endif // PARACHUTEMODEL_H
