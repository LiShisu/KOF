#ifndef CHARACTERSHOW_H
#define CHARACTERSHOW_H

#include <QGraphicsItem>
#include <QGraphicsPixmapItem>
#include <QGraphicsTextItem>
#include <QPropertyAnimation>
#include <QGraphicsScene>

class CharacterShow : public QObject,public QGraphicsItem
{
    Q_OBJECT
    Q_PROPERTY(QPointF pos READ pos WRITE setPos)
public:

    CharacterShow();

    // 设置要显示的角色信息
    void setCharacterInfo(const QString &name, const QPixmap &image);

    // 从左侧平滑滑入
    void slideInFromLeft(qreal targetX, qreal targetY);

    // 平滑隐藏
    void slideOut();

    // QGraphicsItem接口
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

    // 位置属性，用于动画
    QPointF pos() const { return m_pos; }
    void setPos(const QPointF &pos) { m_pos = pos; update(); }

private:
    QPointF m_pos;
    QPixmap m_characterImage;
    QString m_characterName;


    QPropertyAnimation *m_positionAnimation;
    QPropertyAnimation *m_opacityAnimation;

};

#endif // CHARACTERSHOW_H
