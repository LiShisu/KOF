#include "../otherH/card.h"
#include "mainwindow.h"
#include <QPainter>
#include <QFont>
#include <QFontMetrics>

Card::Card(const QString &name, const QString &imagePath,
                             qreal size, QGraphicsItem *parent)
    : HexagonItem(size, parent), m_name(name)
{

    m_image = QPixmap(imagePath);
    if (m_image.isNull()) {
        // 使用默认图片或显示错误信息
        m_image = QPixmap(100, 100);
        m_image.fill(Qt::gray);
    }
}

void Card::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    // 先绘制六边形背景
    HexagonItem::paint(painter, option, widget);

    // 绘制角色图片
    if (!m_image.isNull()) {
        // 计算适合六边形内部的图片区域
        qreal imageSize = m_size * 0.98;
        QRectF imageRect(-imageSize/2, -imageSize/2, imageSize, imageSize);
        painter->drawPixmap(imageRect.toRect(), m_image.scaled(imageRect.size().toSize(),
                                                               Qt::KeepAspectRatio,
                                                               Qt::SmoothTransformation));
    }

    // 绘制角色名称
    QFont font = painter->font();
    font.setBold(true);
    font.setPointSizeF(m_size * 0.15); // 根据六边形大小调整字体
    painter->setFont(font);

    //QFontMetrics fm(font);
    //QRect textRect = fm.boundingRect(m_name);
    painter->setPen(Qt::white);
    painter->drawText(QRectF(-m_size*0.7, m_size*0.6, m_size*1.4, m_size*0.3),
                      Qt::AlignCenter, m_name);
}

QString Card::name() const
{
    return m_name;
}

void Card::setName(const QString &name)
{
    m_name = name;
    update();
}

QPixmap Card::image() const
{
    return m_image;
}

void Card::setImage(const QPixmap &image)
{
    m_image = image;
    update();
}
void Card::mousePressEvent(QGraphicsSceneMouseEvent *event)
{

    MainWindow* mainWindow = qobject_cast<MainWindow*>(scene()->parent());

    if (mainWindow)
        qDebug() << "card is pressed";
    else
        return;

    mainWindow->setPlayScene("hongkong",name(),"lori");
    QGraphicsItem::mousePressEvent(event);
}

