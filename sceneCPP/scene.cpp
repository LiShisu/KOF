#include"sceneH/scene.h"

Scene::Scene(QObject *parent) : QGraphicsScene(parent){
    sound = new QMediaPlayer;
    audioOutput = new QAudioOutput;
    sound->setAudioOutput(audioOutput);
    audioOutput->setVolume(1.0);
    map=nullptr;
    timer = new QTimer;
    //每隔33毫秒，也就是一帧触发一次相关事件，可用于场景更新或动画帧切换
    timer->start(33);
    //设置图形场景中的项目索引方式为不设置索引
    setItemIndexMethod(QGraphicsScene::NoIndex);
    connect(timer, &QTimer::timeout, this, &Scene::advance);
}

Scene::~Scene(){
    sound->stop();
    delete sound;
    delete audioOutput;
    delete timer;
    delete map;

    sound = nullptr;
    audioOutput = nullptr;
    timer = nullptr;
    map = nullptr;

    clear();  // QGraphicsScene::clear() 会删除所有子项
}
/*
 * 背景有两种，一种是游戏外的png,一种是游戏内的gif
 * 根据url后缀的不同分别用QPixmap和Qmovie进行处理
 * map前可能是map可能是pixmap?
 * */
void Scene::setMap(QString url){
    if(url.endsWith(".png")){
        pixmap=new QPixmap(url);
        setBackgroundBrush(*pixmap);
    }
    else if(url.endsWith(".gif"))
    {
    if (pixmap != nullptr)
    delete pixmap;
    if (map != nullptr)
    delete map;
    map = new QMovie(url);
    map->start();
    }
}

void Scene::advance(){
    if(map){
        QImage temp = map->currentImage();
        QTransform transform;
        transform.scale(1.125, 1.4);
        temp = temp.transformed(transform);
        setBackgroundBrush(temp);
    }
}

void Scene::setSound(QString url){
    if (sound->isPlaying())
        sound->stop();
    sound->setSource(QUrl(url));
    sound->play();

}
