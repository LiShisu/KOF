#ifndef CARD_H
#define CARD_H

#include "hexagonitem.h"

class Card :public HexagonItem
{
public:
    int counter;
    QString text;

    Card(const QString &name, const QString &imagePath, qreal size, QGraphicsItem *parent = nullptr);


    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    QString name() const;
    void setName(const QString &name);


    QPixmap image() const;
    void setImage(const QPixmap &image);
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;

private:
    QString m_name;
    QPixmap m_image;
};
#endif // CARD_H
