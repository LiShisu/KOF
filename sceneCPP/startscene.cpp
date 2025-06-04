#include "sceneH/startScene.h"
#include "otherH/StartButton.h"

StartScene::StartScene(QObject *parent) : Scene(parent){
    setSound("qrc:/audio/startBGM.mp3",true);
    /*
    QImage originalImage(":/images/start.png");
    QTransform transform;
    transform.scale(1.45, 1.62);
    QImage resizedImage = originalImage.transformed(transform);
    QBrush brush(resizedImage);
    setBackgroundBrush(brush);
*/
    setMap(":/images/start.png");

    //setSceneRect(0, 0, 900, 600);

    StartButton * startButton = new StartButton(true);
    startButton->setPos(70,400);
    addItem(startButton);
    StartButton * startButton2 = new StartButton(false);
    startButton2->setPos(470,400);
    addItem(startButton2);
}
