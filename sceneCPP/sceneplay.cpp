#include "sceneH/scenePlay.h"
#include "playerH/aiplayer.h"
#include "playerH/user1.h"
#include "playerH/user2.h"
#include "qevent.h"


//做代理工厂
ScenePlay::ScenePlay(QString mapName,QObject *parent) : Scene(parent){
    setSound("qrc:/audio/music.mp3",true);
    setMap(":/images/"+mapName+".gif");
    playTimer = new QTimer;
    playTimer->start(33);
    backgroundTimer = new QTimer;
    backgroundTimer->start(33);

    connect(playTimer, &QTimer::timeout, this, &QGraphicsScene::advance);
    connect(playTimer, &QTimer::timeout, this, &ScenePlay::checkResult);
    connect(backgroundTimer, &QTimer::timeout, this, &ScenePlay::mapMovie);

    setFocus();
}

ScenePlay::~ScenePlay(){
    delete playTimer;
    delete backgroundTimer;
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
    player1->endPlay();
    player2->endPlay();
    if (!player1->character->isAlive()){
        player1->healthBar->setHealth(0);
        QTimer::singleShot(1000, [this](){
            emit lose();
        });
    }else {
        player2->healthBar->setHealth(0);
        QTimer::singleShot(1000, [this](){
            emit win();
        });
    }
    playTimer->stop();
}

void ScenePlay::setPlayer1(QString name){
    delete player1;
    player1 = new User1(Player::selectCharacter(name));
    player1->setPos(100, 400);
    addItem(player1);

    auto healthBar1 = new HealthBar(player1->character->getHealth());
    healthBar1->setPos(50, 20);
    addItem(healthBar1);
    player1->setHealthBar(healthBar1);
}

void ScenePlay::setPlayer2(QString name){
    delete player2;
    player2 = new User2(Player::selectCharacter(name));
    player2->setPos(800, 400);
    addItem(player2);

    auto healthBar2 = new HealthBar(player2->character->getHealth());
    healthBar2->setPos(650, 20);
    addItem(healthBar2);
    player2->setHealthBar(healthBar2);
}

void ScenePlay::setAIPlayer(QString name) {
    delete player2;
    player2 = new AIPlayer(Player::selectCharacter(name));
    player2->setPos(800, 400);
    addItem(player2);

    auto healthBar2 = new HealthBar(player2->character->getHealth());
    healthBar2->setPos(650, 20);
    addItem(healthBar2);
    player2->setHealthBar(healthBar2);
}

void ScenePlay::mapMovie(){
    if (map == nullptr) return;
    QImage temp = map->currentImage();
    QTransform transform;
    transform.scale(1.125, 1.4);
    temp = temp.transformed(transform);
    setBackgroundBrush(temp);
}

void ScenePlay::keyPressEvent(QKeyEvent *event) {
    if (player1 && player1->isMyKey(event->key())) {
        player1->keyPressEvent(event);
    }
    if (player2 && player2->isMyKey(event->key())) {
        player2->keyPressEvent(event);
    }
}

void ScenePlay::keyReleaseEvent(QKeyEvent *event) {
    if (player1 && player1->isMyKey(event->key())) {
        player1->keyReleaseEvent(event);
    }
    if (player2 && player2->isMyKey(event->key())) {
        player2->keyReleaseEvent(event);
    }
}
