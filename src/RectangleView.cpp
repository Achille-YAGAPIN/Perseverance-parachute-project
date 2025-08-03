#include "RectangleView.h"
#include <QPainter>
#include <cmath>

RectangleView::RectangleView(ParachuteModel* model, QWidget* parent)
    : QWidget(parent), model(model) {
    if (model->getBackgroundAnimation()) {
                connect(model->getBackgroundAnimation(), &QMovie::frameChanged,
                        this, &RectangleView::updateAnimation);
            }
}

RectangleView::~RectangleView() {
    if (model->getBackgroundAnimation()) {
        disconnect(model->getBackgroundAnimation(), nullptr, this, nullptr);
    }
}

void RectangleView::updateAnimation() {
    if (model->isAnimatedBackgroundEnabled()) {
        currentAnimationFrame = model->getBackgroundAnimation()->currentPixmap();
        update();
    }
}

void RectangleView::paintEvent(QPaintEvent* event) {
    Q_UNUSED(event);
    if (!model) return;

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    //Dessin du fond animé
    if (model->isAnimatedBackgroundEnabled()) {
        if (!currentAnimationFrame.isNull()) {
            // Ajuste l'image à la taille du widget en conservant les proportions
            QPixmap scaled = currentAnimationFrame.scaled(
                size(),
                Qt::KeepAspectRatioByExpanding,
                Qt::SmoothTransformation
            );
            painter.drawPixmap(rect(), scaled);
        }
    } else {
        // Ajouter un fond blanc
        painter.fillRect(rect(), Qt::white);
    }

    const int rows = model->getBits(); 
    const int cols = 1 + (model->getLast1Bit() + (rows - model->getLast1Bit()%rows -1))/rows;
    auto binaryData = model->getBinaryEncoding();

    // Par exemple, ici on détermine une échelle basée sur la taille de la fenêtre.
    const double scale = 1;
    const double cellWidth = scale * pow(height() * width(), 0.495) / (cols + rows);
    const double cellHeight = scale * pow(height() * width(), 0.495) / (cols + rows);

    // Calcul de la taille totale de la grille
    const double totalWidth = cols * cellWidth;
    const double totalHeight = rows * cellHeight;

    // Calcul des offsets pour centrer la grille
    const double offsetX = (width() - totalWidth) / 2.0;
    const double offsetY = (height() - totalHeight) / 2.0;

    // Dessiner les cercles
    int indexBit1 = 0;
    for (int col = 0; col < cols; ++col) {
        for (int row = 0; row < rows; ++row) {
            const int index = col * rows + row;

            // Position du cercle avec offsets
            const double x = offsetX + col * cellWidth;
            const double y = offsetY + row * cellHeight;
            
            // Dessin du cercle rempli
            if (model->getRandomColor()) {
                if (binaryData[index]){
                    painter.setBrush(model->getRandomColors(indexBit1));
                    indexBit1++;
                } else {
                    painter.setBrush(model->getBit0Color());
                }
            } else {
                painter.setBrush(binaryData[index] ? model->getBit1Color() : model->getBit0Color());
            }
            painter.drawEllipse(x, y, cellWidth, cellHeight);
        }
    }
}
