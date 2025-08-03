#ifndef PARACHUTEWIDGET_H
#define PARACHUTEWIDGET_H

#include <QWidget>
#include <QLabel>
#include <QSizePolicy>
#include <QLineEdit>
#include <QSlider>
#include <QSpinBox>
#include <QCheckBox> 
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>

#include "ParachuteModel.h"
#include "ParachuteView.h"
#include "RectangleView.h"

class ParachuteWidget : public QWidget {
    Q_OBJECT
public:
    explicit ParachuteWidget(QWidget* parent = nullptr);
    ~ParachuteWidget();
    public:
    QString getMessage() const;
    void setMessage(const QString& message);
    int getBits() const;
    void setBits(int value);
    int getSectors() const;
    int getTracks() const;
    void setSectors(int value);
    void setTracks(int value);
    void setAutoSectors(bool checked);
    void setAutoTracks(bool checked);
    bool isAutoSectors() const;
    bool isAutoTracks() const;
    QColor getBit1Color() const;
    QColor getBit0Color() const;
    void setColors(const QColor &bit1Color, const QColor &bit0Color);
    bool isRandomColor() const;
    void setRandomColors(bool checked);
    void setValuesliderSectors(int value);
    void setValuesliderTracks(int value);
    void setAnimatedBackground(bool enabled);
    void updateUI();
private slots:
    void onTextChanged(const QString &text);
    void onBitsChanged(int value);
    void onSectorsChanged(int value);
    void onTracksChanged(int value);
    void onSectorsCheckBoxToggled(bool checked);  // Slot pour la checkbox des secteurs
    void onTracksCheckBoxToggled(bool checked);   // Slot pour la checkbox des pistes
private:
    ParachuteModel* model;
    ParachuteView* viewParachute;       // Zone de dessin du parachute
    RectangleView* viewRectangle;       // Zone de dessin du rectangle

    QLabel* labelPhrase;
    QLabel* labelBits;
    QLabel* labelSectors;
    QLabel* labelTracks;
    QLineEdit* textInput;               // Barre de saisie pour le message
    QSlider* sliderBits;
    QSlider* sliderSectors;             // Slider pour ajuster le nombre de secteurs
    QSlider* sliderTracks;              // Slider pour ajuster le nombre de pistes
    QCheckBox* checkBoxSectors;         // Checkbox pour envoyer 1 ou 0 pour les secteurs
    QCheckBox* checkBoxTracks;          // Checkbox pour envoyer 1 ou 0 pour les pistes
    QPushButton* toggleBackgroundButton;
};

#endif // PARACHUTEWIDGET_H
