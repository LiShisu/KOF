#ifndef OTHER_H
#define OTHER_H

#include <QGraphicsItem>
#include <QPainter>
#include <QtWidgets>

class Other : public QGraphicsItem
{
public:
    //enum { Type = UserType + 3};
    Other();
    virtual ~Other();
    //int type() const override;
};

#endif // OTHER_H
