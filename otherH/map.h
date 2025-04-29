#ifndef MAP_H
#define MAP_H

#include "other.h"

class Map:public Other{
public:
    Map();
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
};

#endif // MAP_H
