#include "../otherH/hexagonitem.h"

HexagonItem::HexagonItem(qreal size, QGraphicsItem *parent)
    : QGraphicsItem(parent), m_size(size), m_color(Qt::blue), m_state(Normal)
{
    setAcceptHoverEvents(true);
    //setFlag允许该图形项被用户选中
    setFlag(QGraphicsItem::ItemIsSelectable);
    updatePoints();
}

//返回六边形的边界矩形，略微扩大（+4）以包含描边和悬停效果。
QRectF HexagonItem::boundingRect() const
{
    return QRectF(-m_size - 2, -m_size - 2, m_size * 2 + 4, m_size * 2 + 4);
}
//paint被update自动调用
void HexagonItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(widget)
    Q_UNUSED(option)

    painter->setRenderHint(QPainter::Antialiasing);

    // 根据状态选择颜色，悬停时变亮，禁用时变暗
    QColor fillColor = m_color;
    if (m_state == Hovered) {
        fillColor = fillColor.lighter(150);
    } else if (m_state == Selected) {
        fillColor = fillColor.lighter(200);
    } else if (m_state == Disabled) {
        fillColor = fillColor.darker(150);
    }

    // 绘制六边形
    QPen pen(Qt::white, 1);
    painter->setPen(pen);
    painter->setBrush(fillColor);
    painter->drawPolygon(m_points.data(), m_points.size());

    // 选中状态绘制黄色边框
    if (m_state == Selected) {
        QPen selectionPen(Qt::yellow, 2);
        painter->setPen(selectionPen);
        painter->drawPolygon(m_points.data(), m_points.size());
    }
}

void HexagonItem::setColor(const QColor &color)
{
    m_color = color;
    update();
}

void HexagonItem::setState(State state)
{
    if (m_state != state) {
        m_state = state;
        update();
    }
}

HexagonItem::State HexagonItem::state() const
{
    return m_state;
}

QPointF HexagonItem::center() const
{
    return QPointF(0, 0);
}

void HexagonItem::hoverEnterEvent(QGraphicsSceneHoverEvent *event)
{
    if (m_state != Disabled && m_state != Selected) {
        setState(Hovered);
    }
    QGraphicsItem::hoverEnterEvent(event);
}

void HexagonItem::hoverLeaveEvent(QGraphicsSceneHoverEvent *event)
{
    if (m_state == Hovered) {
        setState(Normal);
    }
    QGraphicsItem::hoverLeaveEvent(event);
}



//计算六边形的六个顶点坐标，通过三角函数实现。
void HexagonItem::updatePoints()
{
    m_points.clear();
    for (int i = 0; i < 6; ++i) {
        qreal angle = 2 * M_PI / 6 * (i ); // 使六边形边朝上
        qreal x = m_size * cos(angle);
        qreal y = m_size * sin(angle);
        m_points.append(QPointF(x, y));
    }
}
