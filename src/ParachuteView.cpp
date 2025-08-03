#include "ParachuteView.h"
#include <QPainter>
#include <cmath>

ParachuteView::ParachuteView(ParachuteModel* model, QWidget* parent)
    : QWidget(parent), model(model) {
    if (model->getBackgroundAnimation()) {
                connect(model->getBackgroundAnimation(), &QMovie::frameChanged,
                        this, &ParachuteView::updateAnimation);
            }
}

ParachuteView::~ParachuteView() {
    if (model->getBackgroundAnimation()) {
        disconnect(model->getBackgroundAnimation(), nullptr, this, nullptr);
    }
}

void ParachuteView::updateAnimation() {
    if (model->isAnimatedBackgroundEnabled()) {
        currentAnimationFrame = model->getBackgroundAnimation()->currentPixmap();
        update();
    }
}

void ParachuteView::paintEvent(QPaintEvent* event) {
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

    int centerX = width() / 2;
    int centerY = height() / 2;
    int radius = qMin(centerX, centerY) - 20; // Facteur d'échelle = 1.0

    int sectors = model->getSectors();
    int tracks = model->getTracks();
    auto binaryData = model->getBinaryEncoding();

    // Dessiner les trapezes
    int indexBit1 = 0;
    for (int t = 0; t < tracks; ++t) {
        for (int s = 0; s < sectors; ++s) {
            int index = t * sectors + s;
            if (index >= binaryData.size()) break;

            double angle1 = (2 * M_PI * s) / sectors;
            double angle2 = (2 * M_PI * (s + 1)) / sectors;
            double innerR = radius * t / tracks;
            double outerR = radius * (t + 1) / tracks;

            QPolygonF trapezoid;
            trapezoid << QPointF(centerX + innerR * cos(angle1), centerY + innerR * sin(angle1))
                      << QPointF(centerX + innerR * cos(angle2), centerY + innerR * sin(angle2))
                      << QPointF(centerX + outerR * cos(angle2), centerY + outerR * sin(angle2))
                      << QPointF(centerX + outerR * cos(angle1), centerY + outerR * sin(angle1));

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
            painter.drawPolygon(trapezoid);
        }
    }
}
