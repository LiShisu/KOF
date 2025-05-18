#include "sceneH/scenePlay.h"

ScenePlay::ScenePlay(QString mapName,QObject *parent) : Scene(parent){
    setSound("qrc:/audio/music.mp3");
    setMap(":/images/"+mapName+".gif");

    setSceneRect(0, 0, 900, 600);
    setPlayer1("kyo");

    connect(timer, &QTimer::timeout, this, &QGraphicsScene::advance);
}
