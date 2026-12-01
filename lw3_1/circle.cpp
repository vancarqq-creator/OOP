#include "circle.h"

CCircle::CCircle(int x, int y) : _x(x), _y(y), _selected(false)
{
}

void CCircle::draw(QPainter &painter) const
{
    if (_selected)
        painter.setPen(QPen(Qt::red, 3));
    else
        painter.setPen(QPen(Qt::black, 1));

    painter.setBrush(QColor(173, 216, 230, 160));

    painter.drawEllipse(QPoint(_x, _y), RADIUS, RADIUS);
}

bool CCircle::contains(int x, int y) const
{
    const int dx = x - _x;
    const int dy = y - _y;
    return dx * dx + dy * dy <= RADIUS * RADIUS;
}

bool CCircle::isSelected() const
{
    return _selected;
}

void CCircle::setSelected(bool selected)
{
    _selected = selected;
}
