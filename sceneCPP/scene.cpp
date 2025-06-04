#include "sceneH/scene.h"

Scene::Scene(QObject *parent) : QGraphicsScene(parent){
    sound = new QMediaPlayer;
    audioOutput = new QAudioOutput;
    sound->setAudioOutput(audioOutput);
    audioOutput->setVolume(1.0);
    map=nullptr;
    player1=player2=nullptr;
    //设置图形场景中的项目索引方式为不设置索引
    setItemIndexMethod(QGraphicsScene::NoIndex);
    setSceneRect(0, 0, 900, 600);
}

Scene::~Scene(){
    sound->stop();
    delete sound;
    delete audioOutput;
    delete map;
    delete player1;
    delete player2;

    sound = nullptr;
    audioOutput = nullptr;
    map = nullptr;
    player1 = nullptr;
    player2 = nullptr;

    clear();  // QGraphicsScene::clear() 会删除所有子项
}
/*
 * 背景有两种，一种是游戏外的png,一种是游戏内的gif
 * 根据url后缀的不同分别用QPixmap和Qmovie进行处理
 * map前可能是map可能是pixmap?
 * */
void Scene::setMap(QString url){
    if(url.endsWith(".png")){
        setBackgroundBrush(QPixmap(url).scaled(900,600));
    }
    else if(url.endsWith(".gif")){
        delete map;
        map = new QMovie(url);
        map->start();
    }
}

void Scene::setSound(QString url,bool loop){
    if (sound->isPlaying())
        sound->stop();
    sound->setSource(QUrl(url));
    if(loop)
        sound->setLoops(QMediaPlayer::Infinite);
    else
        sound->setLoops(QMediaPlayer::Once);
    sound->play();
}
