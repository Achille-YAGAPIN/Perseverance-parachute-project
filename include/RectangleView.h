#ifndef RECTANGLEVIEW_H
#define RECTANGLEVIEW_H

#include <QWidget>
#include "ParachuteModel.h"

class RectangleView : public QWidget {
    Q_OBJECT
public:
    explicit RectangleView(ParachuteModel* model, QWidget* parent = nullptr);
    ~RectangleView();
protected:
    void paintEvent(QPaintEvent* event) override;

public slots:
    void updateAnimation();

private:
    ParachuteModel* model;
    QPixmap currentAnimationFrame;
};

#endif // RECTANGLEVIEW_H