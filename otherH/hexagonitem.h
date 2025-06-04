#ifndef HEXAGONITEM_H
#define HEXAGONITEM_H
//六边形基类,处理基本绘制和交互

#include <QGraphicsItem>
#include <QPainter>
#include <QStyleOption>
#include <QWidget>
#include <QPen>
#include <QBrush>
#include <QColor>
#include <QVector>
#include <QPointF>
#include <QObject>
class HexagonItem : public QGraphicsItem
{

public:
    enum State { Normal, Hovered, Selected, Disabled };

    HexagonItem(qreal size, QGraphicsItem *parent = nullptr);

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

    void setColor(const QColor &color);
    void setState(State state);
    State state() const;


    QPointF center() const;

protected:
    void hoverEnterEvent(QGraphicsSceneHoverEvent *event) override;
    void hoverLeaveEvent(QGraphicsSceneHoverEvent *event) override;


protected:
    qreal m_size;           // 六边形大小
    QColor m_color;         // 基本颜色
    State m_state;          // 当前状态
    QVector<QPointF> m_points; // 六边形顶点

    void updatePoints();    // 更新六边形顶点坐标
};
#endif // HEXAGONITEM_H
