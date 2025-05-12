#include "sceneH/scenePlay.h"
#include "characterH/kyo.h"

ScenePlay::ScenePlay(QString mapName,QObject *parent) : Scene(parent){
    setSound("qrc:/audio/music.mp3");
    setMap(":/images/"+mapName+".gif");

    setSceneRect(0, 0, 900, 600);
    Kyo* player1=new Kyo();
    player1->setPos(100,500);
    addItem(player1);
}
