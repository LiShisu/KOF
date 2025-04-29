#include "playerH/player.h"
#include <QKeyEvent>
#include <QTimer>

Player::Player(Character* character,QGraphicsItem *parent):QGraphicsObject(parent){
    this->character=character;

    // 定义键集合数组
    const QList<int> keys = {
        Qt::Key_A, Qt::Key_W, Qt::Key_S, Qt::Key_D,
        Qt::Key_U, Qt::Key_I, Qt::Key_O,
        Qt::Key_J, Qt::Key_K, Qt::Key_L
    };

    // 循环插入
    for (int key : keys) {
        m_keyPressTimes.insert(key, -1);
    }

    /*
    QTimer* m_cleanTimer = new QTimer;
    connect(m_cleanTimer, &QTimer::timeout,this, [this]() {
        qint64 currentTime = QDateTime::currentMSecsSinceEpoch();
        QHash<int, qint64>::iterator it = m_keyPressTimes.begin();
        while (it != m_keyPressTimes.end()) {
            if (currentTime - it.value() > DOUBLE_PRESS_THRESHOLD) {
                it = m_keyPressTimes.erase(it); // 清除超时记录
            } else {
                ++it;
            }
        }
    });
    m_cleanTimer->start(100); // 每100ms清理一次
    */
}

Player::~Player(){
    delete character;
}

int Player::type() const{
    return Type;
}

void Player::keyPressEvent(QKeyEvent* event){
    QGraphicsObject::keyPressEvent(event);
    int key = event->key();
    qint64 currentTime = QDateTime::currentMSecsSinceEpoch();
    if (m_keyPressTimes.contains(key)) {

        if (m_keyPressTimes.value(key) == -1) return;

        qint64 lastPressTime = m_keyPressTimes.value(key);
        if (currentTime - lastPressTime < DOUBLE_PRESS_THRESHOLD) {
            doublePress(key); // 触发快速前进/后退
        }else{
            singlePress(key);
        }
        m_keyPressTimes[key] = currentTime; // 更新最新按键时间
    }
}

void Player::keyReleaseEvent(QKeyEvent* event){
    QGraphicsObject::keyReleaseEvent(event);
    int key = event->key();
    switch(key){
    case Qt::Key_A:
        character->setX(character->x()-10);
        character->moveBackward();
        break;
    case Qt::Key_D:
        character->setX(character->x()+10);
        character->moveForward();
        break;
    case Qt::Key_W:
        character->jump();
        break;
    case Qt::Key_S:
        character->crouch();
        break;
    case Qt::Key_U:
        character->punch();
        break;
    case Qt::Key_I:
        character->kick();
        break;
    }
}

void Player::singlePress(int key){
    switch(key){
    case Qt::Key_W:
        break;
    case Qt::Key_S:
        character->standUp();
        break;
    case Qt::Key_A:
    case Qt::Key_D:
    case Qt::Key_U:
    case Qt::Key_I:
        character->normal();
        break;
    }
}

void Player::doublePress(int key){
    switch(key){
    case Qt::Key_A:
        character->setX(character->x()-10);
        character->specialMove(1);
        break;
    case Qt::Key_D:
        character->setX(character->x()+10);
        character->specialMove(2);
        break;
    }
}
