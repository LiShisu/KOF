#include "sceneH/scenePlay.h"


//做代理工厂
ScenePlay::ScenePlay(QString mapName,QObject *parent) : Scene(parent){
    setSound("qrc:/audio/music.mp3");
    QString background;
    if(mapName=="hongkong")
        background=":/images/"+mapName+".gif";
else if(mapName=="select")
        background=":/images/"+mapName+".png";
    setMap(background);
    setSceneRect(0, 0, 900, 600);
}



