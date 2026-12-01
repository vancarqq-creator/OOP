#ifndef CIRCLE_H
#define CIRCLE_H

#include <QPainter>

class CCircle
{
public:
    static constexpr int RADIUS = 30;

    CCircle(int x, int y);

    void draw(QPainter &painter) const;
    bool contains(int x, int y) const;

    bool isSelected() const;
    void setSelected(bool selected);

private:
    int _x;
    int _y;
    bool _selected;
};

#endif
