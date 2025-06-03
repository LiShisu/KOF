#include "../sceneH/startScene.h"
#include "../otherH/StartButton.h"

StartScene::StartScene(QGraphicsView* view,QObject *parent) : Scene(parent),m_view(view){
    setSound("qrc:/audio/music.mp3");
    QImage originalImage(":/images/start.png");
    QTransform transform;
    transform.scale(1.45, 1.62);
    QImage resizedImage = originalImage.transformed(transform);
    QBrush brush(resizedImage);
    setBackgroundBrush(brush);
    //setMap(":/images/start.png");

    setSceneRect(0, 0, 900, 600);

    StartButton * startButton = new StartButton;
    startButton->setPos(70,400);
    addItem(startButton);
    //qDebug() << "addItem";

    // 调整视图以适应场景（如果视图指针有效）
    if (m_view) {
        m_view->fitInView(sceneRect(), Qt::KeepAspectRatio);
    }
}
