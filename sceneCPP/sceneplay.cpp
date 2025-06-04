#include "sceneH/scenePlay.h"

ScenePlay::ScenePlay(QString mapName,QObject *parent) : Scene(parent){
    setSound("qrc:/audio/music.mp3");
    setMap(":/images/"+mapName+".gif");
    playTimer = new QTimer;
    playTimer->start(33);

    setSceneRect(0, 0, 900, 600);
    connect(playTimer, &QTimer::timeout, this, &QGraphicsScene::advance);
    connect(playTimer, &QTimer::timeout, this, &ScenePlay::checkResult);
}

ScenePlay::~ScenePlay(){
    delete playTimer;
}

void ScenePlay::setPlayerCharacters(const QString &player1Name, const QString &player2Name)
{
    setPlayer1(player1Name);
    setAIPlayer(player2Name);
}

void ScenePlay::checkResult(){
    if (player1 == nullptr || player2 == nullptr) return;
    if(player1->character->isAlive() && player2->character->isAlive())
        return;

    qDebug()<<"end!";
    playTimer->stop();
    player1->endPlay();
    player2->endPlay();
    if (!player1->character->isAlive()){
        player1->healthBar->setHealth(0);
        emit lose();
    }else {
        player2->healthBar->setHealth(0);
        emit win();
    }

}
