#include "../otherH/basicButton.h"
#include "mainwindow.h"
#include <QPainter>

BasicButton::BasicButton(){
    width = 100;
    height = 10;
    setAcceptHoverEvents(true);//允许悬停事件
    setFlag(ItemIsSelectable);  // 允许选中
    setFlag(ItemIsFocusable);   // 允许焦点
}

BasicButton::~BasicButton() = default;

QRectF BasicButton::boundingRect() const{
    return QRectF(0,0,width,height);
}

void BasicButton::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget){
    Q_UNUSED(option);
    Q_UNUSED(widget);
    painter->setRenderHint(QPainter::Antialiasing); // 抗锯齿

    // 绘制图片
    if (!image.isNull()) {
        painter->drawPixmap(0,0,image);
    }

    // 绘制按下状态边框
    if (m_isPressed) {
        QPen pen(Qt::yellow, 2);
        painter->setPen(pen);
        painter->drawRect(boundingRect().adjusted(1, 1, -1, -1));
    }

}

void BasicButton::setImage(QPixmap pixmap){
    if (!pixmap.isNull()) {
        image=pixmap;
        width = pixmap.width();
        height = pixmap.height();
        update();
        // update() 方法的调用会触发 paint() 函数的执行,paint() 是由 Qt 自动调用的
}
}
