#ifndef CARD_H
#define CARD_H

#include "hexagonitem.h"

class Card : public QObject,public HexagonItem
//如果一个类需要使用 Qt 的元对象系统（也就是要使用信号槽机制），那么QObject必须是该类的第一个直接基类
{
     Q_OBJECT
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
signals:
    void clicked(Card *card);
private:
    QString m_name;
    QPixmap m_image;
};
#endif // CARD_H
