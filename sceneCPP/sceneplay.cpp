#include "sceneH/scenePlay.h"

ScenePlay::ScenePlay(QString mapName,QObject *parent) : Scene(parent){
    setSound("qrc:/audio/music.mp3");
    setMap(":/images/"+mapName+".gif");

    setSceneRect(0, 0, 900, 600);
    connect(timer, &QTimer::timeout, this, &QGraphicsScene::advance);
}
void ScenePlay::setPlayerCharacters(const QString &player1Name, const QString &player2Name)
{
    setPlayer1(player1Name);
    setAIPlayer(player2Name);
}
