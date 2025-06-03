#include "sceneH/scene.h"
#include "playerH/aiplayer.h"
#include "playerH/user1.h"
#include "playerH/user2.h"

Scene::Scene(QObject *parent) : QGraphicsScene(parent){
    sound = new QMediaPlayer;
    audioOutput = new QAudioOutput;
    sound->setAudioOutput(audioOutput);
    audioOutput->setVolume(1.0);
    map=nullptr;
    player1=player2=nullptr;
    timer = new QTimer;
    //每隔33毫秒，也就是一帧触发一次相关事件，可用于场景更新或动画帧切换
    timer->start(33);
    //设置图形场景中的项目索引方式为不设置索引
    setItemIndexMethod(QGraphicsScene::NoIndex);
    connect(timer, &QTimer::timeout, this, &Scene::mapMovie);
}

Scene::~Scene(){
    sound->stop();
    delete sound;
    delete audioOutput;
    delete timer;
    delete map;
    delete player1;
    delete player2;

    sound = nullptr;
    audioOutput = nullptr;
    timer = nullptr;
    map = nullptr;
    player1 = nullptr;
    player2 = nullptr;

    clear();  // QGraphicsScene::clear() 会删除所有子项
}

void Scene::setMap(QString url){

    //if (map != nullptr)
    delete map;
    map = new QMovie(url);
    map->start();
}

void Scene::mapMovie(){
    QImage temp = map->currentImage();
    QTransform transform;
    transform.scale(1.125, 1.4);
    temp = temp.transformed(transform);
    setBackgroundBrush(temp);
}

void Scene::setSound(QString url){
    if (sound->isPlaying())
        sound->stop();
    sound->setSource(QUrl(url));
    sound->setLoops(QMediaPlayer::Infinite);
    sound->play();
}

void Scene::setPlayer1(QString name){
    delete player1;
    player1 = new User1(Player::selectCharacter(name));
    player1->setPos(100, 400);
    addItem(player1);

    auto healthBar1 = new HealthBar(player1->character->getHealth());
    healthBar1->setPos(50, 20);
    addItem(healthBar1);
    player1->setHealthBar(healthBar1);
}

void Scene::setPlayer2(QString name){
    delete player2;
    player2 = new User2(Player::selectCharacter(name));
    player2->setPos(100, 400);
    addItem(player2);

    auto healthBar2 = new HealthBar(player2->character->getHealth());
    healthBar2->setPos(650, 20);
    addItem(healthBar2);
    player2->setHealthBar(healthBar2);
}

void Scene::setAIPlayer(QString name) {
    delete player2;
    player2 = new AIPlayer(Player::selectCharacter(name));
    player2->setPos(800, 400);
    addItem(player2);

    auto healthBar2 = new HealthBar(player2->character->getHealth());
    healthBar2->setPos(650, 20);
    addItem(healthBar2);
    player2->setHealthBar(healthBar2);
}

