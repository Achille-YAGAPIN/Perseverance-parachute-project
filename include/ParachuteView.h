#ifndef PARACHUTEVIEW_H
#define PARACHUTEVIEW_H

#include <QWidget>
#include "ParachuteModel.h"

class ParachuteView : public QWidget {
    Q_OBJECT
public:
    explicit ParachuteView(ParachuteModel* model, QWidget* parent = nullptr);
    ~ParachuteView();
protected:
    void paintEvent(QPaintEvent* event) override;

public slots:
    void updateAnimation();

private:
    ParachuteModel* model;
    QPixmap currentAnimationFrame;
};

#endif // PARACHUTEVIEW_H
