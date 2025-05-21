#include "playerH/player.h"
#include <QKeyEvent>
#include <QTimer>
#include "characterH/kyo.h"
#include "characterH/lori.h"
#include "qgraphicsscene.h"

Player::Player(Character* character,QGraphicsItem *parent):QGraphicsObject(parent){
    this->character=character;
    character->setParentItem(this);
    isSingle=false;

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

    setFlag(QGraphicsItem::ItemIsFocusable);// 允许通过点击或Tab获取焦点[2,6](@ref)
    setFocus();                       // 主动请求焦点[4](@ref)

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

Character* Player::selectCharacter(QString name){
    if (name == "kyo")
        return new Kyo;
    else if (name == "lori")
        return new Lori;
    else return nullptr;
}

int Player::type() const{
    return Type;
}

QRectF Player::boundingRect() const {
    return character->boundingRect();
}

void Player::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget){
    Q_UNUSED(painter)
    Q_UNUSED(option)
    Q_UNUSED(widget)
}

void Player::advance(int phase){
    if (phase == 0) return;
    checkPosition();
}

void Player::keyPressEvent(QKeyEvent* event){
    //qDebug()<<"pressKey";
    int key = event->key();
    qint64 currentTime = QDateTime::currentMSecsSinceEpoch();

    if (!m_keyPressTimes.contains(key)) return;

    //character->advancePosition();

    if (m_keyPressTimes.value(key) == -1) {
        m_keyPressTimes[key] = currentTime; // 更新最新按键时间
        singlePress(key);
        return;
    }

    qint64 lastPressTime = m_keyPressTimes.value(key);
    if (currentTime - lastPressTime < DOUBLE_PRESS_THRESHOLD && !isSingle) {
        doublePress(key); // 触发快速前进/后退
    }else{
        singlePress(key);
        isSingle = true;
    }
    m_keyPressTimes[key] = currentTime; // 更新最新按键时间

    event->accept();

}

void Player::keyReleaseEvent(QKeyEvent* event){
    int key = event->key();
    qDebug()<<"releaseKey";
    switch(key){
    case Qt::Key_S:
    case Qt::Key_A:
    case Qt::Key_D:
        character->standUp();
        break;
    }
    isSingle = false;
    event->accept();
}

void Player::singlePress(int key){
    switch(key){
    case Qt::Key_A:
        setX(x()-character->speed);
        character->moveBackward();
        //qDebug()<<"A";
        break;
    case Qt::Key_D:
        setX(x()+character->speed);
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

void Player::doublePress(int key){
    switch(key){
    case Qt::Key_D:
        setX(x()+character->speed*2);
        character->fastMove();
        break;
    case Qt::Key_A:
        setX(x()-character->speed*2);
        character->fastMove();
        break;
    case Qt::Key_S:
        character->crouch();
        break;
    }
}

void Player::attack(Player *other){
    other->character->takeDamage(character->attackPower);
}

void Player::hurt(Player *other){
    character->takeDamage(other->character->attackPower);
}

void Player::checkPosition(){
    if (y() > scene()->height()) {
        setY(400);

        // 边界检测
        if (x() < 0) {
            setX(100);
        } else if (x() > scene()->width()) {
            setX(600);
        }
    }
}
void Player::setHealthBar(HealthBar* bar) {
    healthBar = bar;
}

void Player::takeDamage(int dmg) {
    if (healthBar) {
        int newHp = healthBar->getHealth() - dmg;
        healthBar->setHealth(newHp);
        if (newHp <= 0) {
            character->defeat();  // 触发失败动画
        }
    }
}
