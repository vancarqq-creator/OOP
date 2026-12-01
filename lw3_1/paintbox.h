#ifndef PAINTBOX_H
#define PAINTBOX_H

#include <QWidget>
#include "circle.h"
#include "storage.h"

class PaintBox : public QWidget
{
    Q_OBJECT

public:
    explicit PaintBox(QWidget *parent = nullptr);

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;

private:
    void deselectAll();

    Storage<CCircle> _storage;
};

#endif
