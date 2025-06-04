#ifndef BASICBUTTON_H
#define BASICBUTTON_H
#include "other.h"
#include "mainwindow.h"
#include <QGraphicsPixmapItem>
#include <QGraphicsSceneMouseEvent>


class MainWindow;//

class BasicButton : public Other{
public:
    BasicButton();
    virtual ~BasicButton();
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    void setImage(QPixmap pixmap);

protected:
    QPixmap image;
    int width=0;
    int height=0;
    bool m_isPressed=false;
    MainWindow* m_mainWindow=nullptr;
};

#endif // BASICBUTTON_H
