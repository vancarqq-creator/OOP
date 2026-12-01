#include "paintbox.h"

#include <QPainter>
#include <QMouseEvent>
#include <QKeyEvent>

PaintBox::PaintBox(QWidget *parent) : QWidget(parent)
{
    setFocusPolicy(Qt::StrongFocus);
}

void PaintBox::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.fillRect(rect(), Qt::white);

    for (int i = 0; i < _storage.getCount(); ++i)
        _storage.getObject(i)->draw(painter);
}

void PaintBox::mousePressEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton) return;

    const QPoint p = event->position().toPoint();
    const bool ctrl = event->modifiers() & Qt::ControlModifier;

    CCircle *clicked = nullptr;
    for (int i = _storage.getCount() - 1; i >= 0; --i)
    {
        if (_storage.getObject(i)->contains(p.x(), p.y()))
        {
            clicked = _storage.getObject(i);
            break;
        }
    }

    if (clicked != nullptr)
    {
        if (ctrl)
        {
            clicked->setSelected(!clicked->isSelected());
        }
        else
        {
            deselectAll();
            clicked->setSelected(true);
        }
    }
    else
    {
        if (!ctrl) deselectAll();

        const int r = CCircle::RADIUS;
        if (p.x() - r >= 0 && p.x() + r <= width() && p.y() - r >= 0 && p.y() + r <= height())
        {
            _storage.add(new CCircle(p.x(), p.y()));
        }
    }

    update();
}

void PaintBox::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Delete)
    {
        for (int i = _storage.getCount() - 1; i >= 0; --i)
        {
            if (_storage.getObject(i)->isSelected())
                _storage.remove(i);
        }
        update();
    }
    else
    {
        QWidget::keyPressEvent(event);
    }
}

void PaintBox::deselectAll()
{
    for (int i = 0; i < _storage.getCount(); ++i)
        _storage.getObject(i)->setSelected(false);
}
