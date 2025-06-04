#include "mainwindow.h"
#include "../otherH/startButton.h"
#include <QImage>
#include <QTransform>
#include <QTimer>


StartButton::StartButton(bool b)
{
    QImage originalImage;
    if (b)
        originalImage.load(":/images/startbutton.png");
    else
        originalImage.load(":/images/startbutton2.png");
    if (originalImage.isNull()) {
        // 处理图片加载失败的情况
        qDebug() << "Error: startbutton.png not found!";
        return;
    }

    playWithAI = b;


    // 定义缩小比例，宽度缩小为原来的 0.8 倍，高度缩小为原来的 0.8 倍
    QTransform transform;
    transform.scale(0.8, 0.8);

    // 进行缩小操作
    QImage resizedImage = originalImage.transformed(transform);

    // 设置图片
    setImage(QPixmap::fromImage(resizedImage));
    qDebug() << "setImage";
    //在 QGraphicsScene 中，Z 值用于确定图形项的堆叠顺序,会在 Z 值小于 101 的图形项之上显示。
    setZValue(101);
    width = 270;
    height = 80;
    setAcceptHoverEvents(true);
    //设置该按钮对象接受鼠标悬停时间，只有设置为接受悬停时间，相关悬停事件处理函数才会被调用
}

void StartButton::mousePressEvent(QGraphicsSceneMouseEvent* event) {
    event->accept();
    m_isPressed = true;
    update(); // 刷新状态
    MainWindow* mainWindow = qobject_cast<MainWindow*>(scene()->parent());

    if (mainWindow) {
        qDebug() << "pressed";

    mainWindow->setPlayWithAI(playWithAI);
    mainWindow->changeScene("select");
    }
}
/*
void StartButton::mouseReleaseEvent(QGraphicsSceneMouseEvent* event) {
    m_isPressed = false;
    update();
    BasicButton::mouseReleaseEvent(event);
}
*/
void StartButton::hoverEnterEvent(QGraphicsSceneHoverEvent* event) {
    // 悬停放大效果
    QTransform transform;
    transform.scale(1.05, 1.05);
    setTransform(transform);
    BasicButton::hoverEnterEvent(event);
}

void StartButton::hoverLeaveEvent(QGraphicsSceneHoverEvent* event) {
    // 恢复原始大小
    setTransform(QTransform()); // 清除缩放
    m_isPressed = false;
    update();
    BasicButton::hoverLeaveEvent(event);
}


