#include <QKeyEvent>
#include "playerH/player.h"
#include "characterH/kyo.h"
#include "characterH/lori.h"
#include "qgraphicsscene.h"

Player::Player(Character* character,int key_right,int key_left,int key_down,int key_jump,int key_kick,int key_punch,int key_dodge,QGraphicsItem *parent):QGraphicsObject(parent){
    this->character=character;
    character->setParentItem(this);

    attackCounter = 0;

    this->key_right = key_right;
    this->key_left = key_left;
    this->key_down = key_down;
    this->key_jump = key_jump;
    this->key_kick = key_kick;
    this->key_punch = key_punch;
    this->key_dodge = key_dodge;

    m_keyPressTimes.insert(key_right, -1);
    m_keyPressTimes.insert(key_left, -1);
    m_keyPressTimes.insert(key_down, -1);
    m_keyPressTimes.insert(key_jump, -1);
    m_keyPressTimes.insert(key_kick, -1);
    m_keyPressTimes.insert(key_punch, -1);
    m_keyPressTimes.insert(key_dodge, -1);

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

    setFlag(QGraphicsItem::ItemIsFocusable);// 允许通过点击或Tab获取焦点[2,6](@ref)
    setFocus();                       // 主动请求焦点[4](@ref)

}

Player::Player(Character* character,QGraphicsItem *parent):QGraphicsObject(parent){
    this->character=character;
    character->setParentItem(this);
    setFlag(QGraphicsItem::ItemIsFocusable,false);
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
    checkHurt();
    checkDirection();
}


//与窗口边界进行位置检测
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

void Player::checkHurt(){
    if (character->isDodging() || character->isJumping()) return;
    QList<QGraphicsItem *> items = collidingItems();

    if (items.isEmpty()) {
        return;
    }

    Player *other = qgraphicsitem_cast<Player *>(items.at(0));
    if (!other->character->isAttacking()) {
        attackCounter = 0;
        return;
    }

    if (attackCounter == 0)
        this->hurt(other);
}

//生命条
void Player::setHealthBar(HealthBar* bar) {
    healthBar = bar;
}

void Player::hurt(Player *other){
    attackCounter++;
    int attack = other->character->attackPower;
    takeDamage(attack);
}

//受伤
void Player::takeDamage(int dmg) {
    character->takeDamage(dmg);
    if (healthBar) {
        int newHp = healthBar->getHealth() - dmg;
        healthBar->setHealth(newHp);
    }
}

void Player::checkDirection(){
    QList<QGraphicsItem*> items = scene()->items();
    Player* target = nullptr;
    for (auto* item : std::as_const(items)) {
        Player* p = qgraphicsitem_cast<Player *>(item);
        if (p && p != this) {
            target = p;
            break;
        }
    }

    if (!target) return;

    if (target->x()<x())
        character->setFacingDirection(FacingDirection::LEFT);
    else
        character->setFacingDirection(FacingDirection::RIGHT);
}

//碰撞检测
bool Player::collidesWithItem(const QGraphicsItem *other, Qt::ItemSelectionMode mode) const{
    Q_UNUSED(mode)

    return other->type() == Player::Type && qAbs(other->y() - y()) < 30 && qAbs(other->x() - x()) < 50;
}

void Player::keyPressEvent(QKeyEvent* event){
    //qDebug()<<"pressKey";
    int key = event->key();
    qint64 currentTime = QDateTime::currentMSecsSinceEpoch();

    if (!m_keyPressTimes.contains(key)) return;

    if (m_keyPressTimes.value(key) == -1) {
        m_keyPressTimes[key] = currentTime; // 更新最新按键时间
        singlePress(key);
        return;
    }

    qint64 lastPressTime = m_keyPressTimes.value(key);
    if (currentTime - lastPressTime < DOUBLE_PRESS_THRESHOLD) {
        doublePress(key); // 触发快速前进/后退
    }else{
        singlePress(key);
    }
    m_keyPressTimes[key] = currentTime; // 更新最新按键时间

    event->accept();

}

void Player::keyReleaseEvent(QKeyEvent* event){
    //int key = event->key();
    //qDebug()<<"releaseKey";
/*
    if (key == key_down || key == key_right || key == key_left)
        character->standUp();
*/
    event->accept();
}

void Player::singlePress(int key){
    if (key == key_left){
        setX(x()-character->speed);
        character->moveBackward();
    }else if (key == key_right) {
        setX(x()+character->speed);
        character->moveForward();
    }else if (key == key_jump) {
        character->jump();
    }else if (key == key_down) {
        character->crouch();
    }else if (key == key_punch) {
        character->punch();
    }else if (key == key_kick) {
        character->kick();
    }else if (key == key_dodge) {
        character->dodge();
    }
}

void Player::doublePress(int key){
    if (key == key_left){
        setX(x()-character->speed*2);
        character->fastMove();
    }else if (key == key_right) {
        setX(x()+character->speed*2);
        character->fastMove();
    }else if (key == key_down) {
        character->crouch();
    }
}

void Player::endPlay(){
    clearFocus();
    setFlag(QGraphicsItem::ItemIsFocusable,false);// 允许通过点击或Tab获取焦点[2,6](@ref)
}
