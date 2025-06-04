#include"../otherH/characterShow.h"
#include <QPainter>
#include <QFont>
#include <QGraphicsOpacityEffect>
#include <QPropertyAnimation>
#include<QThread>
CharacterShow::CharacterShow()
    : QObject(nullptr), QGraphicsItem(nullptr), m_positionAnimation(nullptr), m_opacityAnimation(nullptr)
{
    // 设置不透明度效果，用于淡入淡出
    QGraphicsOpacityEffect *opacityEffect = new QGraphicsOpacityEffect(this);
    opacityEffect->setOpacity(0.0);
    setGraphicsEffect(opacityEffect);


    // 初始化动画
    m_positionAnimation = new QPropertyAnimation(this, "pos", this);
    m_positionAnimation->setDuration(500); // 动画时长500毫秒
    m_positionAnimation->setEasingCurve(QEasingCurve::OutCubic); // 缓动曲线，使动画更自然

    m_opacityAnimation = new QPropertyAnimation(opacityEffect, "opacity", this);
    m_opacityAnimation->setDuration(300); // 淡入淡出时长300毫秒
}

void CharacterShow::setCharacterInfo(const QString &name, const QPixmap &image)
{
    qDebug() << "Image loaded:" << !image.isNull();
    m_characterName = name;
    m_characterImage = image;
    update();

}

void CharacterShow::slideInFromLeft(qreal targetX, qreal targetY)
{
    // 计算初始位置（屏幕左侧外）
   QPointF startPos(-boundingRect().width(), targetY);
    QPointF endPos(targetX, targetY);
    //QPointF startPos(0, targetY);
    // 设置初始位置并显示
    setPos(startPos);
    setVisible(true);

    // 设置位置动画
    m_positionAnimation->stop();
    m_positionAnimation->setStartValue(startPos);
    m_positionAnimation->setEndValue(endPos);
    m_positionAnimation->start();
    update();
}

void CharacterShow::slideOut()
{
    // 计算结束位置（屏幕左侧外）
    QPointF startPos(pos());
    QPointF endPos(20, pos().y());

    // 设置位置动画
    m_positionAnimation->stop();
    m_positionAnimation->setStartValue(startPos);
    m_positionAnimation->setEndValue(endPos);
    m_positionAnimation->start();
/*
    // 动画结束后隐藏面板
    connect(m_positionAnimation, &QPropertyAnimation::finished, this, [this]() {
        setVisible(false);
    });
*/
    m_opacityAnimation->stop();
    m_opacityAnimation->setStartValue(0.0); // 初始透明
    m_opacityAnimation->setEndValue(1.0); // 最终不透明
    m_opacityAnimation->start();
}


QRectF CharacterShow::boundingRect() const
{
    return QRectF(0, 0, 200, 150);
}

void CharacterShow::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(option);
    Q_UNUSED(widget);
    qDebug() << "paint called";
    painter->setRenderHint(QPainter::Antialiasing);
    painter->setRenderHint(QPainter::SmoothPixmapTransform);

    // 绘制背景
    QRectF backgroundRect(0, 0, 200, 150);
    painter->fillRect(backgroundRect, QBrush(QColor(255, 255, 255, 240)));
    painter->setPen(QPen(QColor(50, 50, 50), 2));
    painter->drawRoundedRect(backgroundRect, 8, 8);

    // 绘制角色图像
    if (!m_characterImage.isNull()) {
        painter->drawPixmap(25, 20, m_characterImage);
    }

    // 绘制角色名称
    QFont font = painter->font();
    font.setBold(true);
    font.setPointSize(12);
    painter->setFont(font);
    painter->setPen(Qt::black);
    painter->drawText(QRectF(20, 180, 160, 30), Qt::AlignCenter, m_characterName);

}
