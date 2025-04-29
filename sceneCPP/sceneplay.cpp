#include "sceneH/scenePlay.h"

ScenePlay::ScenePlay(QObject *parent){
    setSound("qrc:/audio/music.mp3");
    setMap(":/images/hongkong.gif");

    setSceneRect(0, 0, 900, 600);
}
