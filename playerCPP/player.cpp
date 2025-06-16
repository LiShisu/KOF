// player.cpp
#include <QKeyEvent>
#include <QDebug>
#include "playerH/player.h"
#include "characterH/kyo.h"
#include "characterH/lori.h"
#include "qgraphicsscene.h"

Player::Player(Character* character, int key_right, int key_left, int key_down,
               int key_jump, int key_kick, int key_punch, int key_dodge,
               QGraphicsItem *parent)
    : QGraphicsObject(parent), character(character), key_right(key_right),
    key_left(key_left), key_down(key_down), key_jump(key_jump),
    key_kick(key_kick), key_punch(key_punch), key_dodge(key_dodge), attackCounter(0)
{
    character->setParentItem(this);

    // 初始化按键状态
    m_keyStates.insert(key_right, KeyState());
    m_keyStates.insert(key_left, KeyState());
    m_keyStates.insert(key_down, KeyState());
    m_keyStates.insert(key_jump, KeyState());
    m_keyStates.insert(key_kick, KeyState());
    m_keyStates.insert(key_punch, KeyState());
    m_keyStates.insert(key_dodge, KeyState());

    setFlag(QGraphicsItem::ItemIsFocusable);
    //setFocus();
}

Player::Player(Character* character, QGraphicsItem *parent)
    : QGraphicsObject(parent), character(character), attackCounter(0)
{
    character->setParentItem(this);
    setFlag(QGraphicsItem::ItemIsFocusable, false);
}

Player::~Player() {
    delete character;
}

Character* Player::selectCharacter(const QString& name) {
    if (name == "kyo")
        return new Kyo;
    else if (name == "lori")
        return new Lori;
    return nullptr;
}

int Player::type() const {
    return Type;
}

QRectF Player::boundingRect() const {
    return character->boundingRect();
}

void Player::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    Q_UNUSED(painter)
    Q_UNUSED(option)
    Q_UNUSED(widget)
}

void Player::advance(int phase) {
    if (phase == 0) return;
    checkPosition();
    checkHurt();
    checkDirection();
}

// 与窗口边界进行位置检测
void Player::checkPosition() {
    if (!scene()) return;

    // 防止角色超出左边界
    if (x() < 0) {
        setX(0);
    }
    // 防止角色超出右边界
    else if (x() > scene()->width() - boundingRect().width()) {
        setX(scene()->width() - boundingRect().width());
    }

    // 防止角色掉出场景底部
    if (y() > scene()->height()) {
        setY(scene()->height() - boundingRect().height());
    }
}

void Player::checkHurt() {
    if (!scene()) return;

    // 如果角色正在闪避、跳跃或防御，则不受伤害
    if (character->isDodging() || character->isJumping()) return;

    QList<QGraphicsItem *> items = collidingItems();
    if (items.isEmpty()) {
        attackCounter = 0;
        return;
    }

    for (QGraphicsItem* item : std::as_const(items)) {
        Player *other = qgraphicsitem_cast<Player *>(item);
        if (other && other != this && other->character->isAttacking()) {
            this->hurt(other);
            break; // 只处理一次碰撞
        }
    }
}

// 生命条
void Player::setHealthBar(HealthBar* bar) {
    healthBar = bar;
}

void Player::hurt(Player *other) {
    // 防止同一攻击多次计算伤害
    if (attackCounter > 0) return;

    attackCounter++;
    int attack = other->character->attackPower;
    takeDamage(attack);

    // 重置攻击计数器（使用定时器）
    QTimer::singleShot(500,this, [this]() {
        attackCounter = 0;
    });
}

// 受伤
void Player::takeDamage(int dmg) {
    character->takeDamage(dmg);
    if (healthBar) {
        int newHp = healthBar->getHealth() - dmg;
        if (newHp < 0) newHp = 0;
        healthBar->setHealth(newHp);
    }
}

void Player::checkDirection() {
    if (!scene()) return;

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

    if (target->x() < x())
        character->setFacingDirection(FacingDirection::LEFT);
    else
        character->setFacingDirection(FacingDirection::RIGHT);
}

// 碰撞检测
bool Player::collidesWithItem(const QGraphicsItem *other, Qt::ItemSelectionMode mode) const {
    Q_UNUSED(mode)

    if (other->type() != Player::Type) return false;

    // 更精确的碰撞检测
    qreal dx = qAbs(other->x() - x());
    qreal dy = qAbs(other->y() - y());
    qreal distance = qSqrt(dx*dx + dy*dy);

    // 当两个角色足够接近时触发碰撞
    return distance < 100;
}

// 检查是否双击
bool Player::checkForDoublePress(int key, qint64 currentTime) {
    if (!m_keyStates.contains(key)) return false;

    KeyState& state = m_keyStates[key];

    // 第一次按下
    if (state.lastPressTime == -1) {
        state.lastPressTime = currentTime;
        state.pressCount = 1;
        return false;
    }

    // 检查是否在双击时间阈值内
    if (currentTime - state.lastPressTime < DOUBLE_PRESS_THRESHOLD) {
        state.pressCount++;
        state.lastPressTime = currentTime;

        // 检测到双击
        if (state.pressCount >= 2) {
            state.pressCount = 0; // 重置计数器
            return true;
        }
    } else {
        // 超时，重置状态
        state.pressCount = 1;
        state.lastPressTime = currentTime;
    }

    return false;
}

void Player::keyPressEvent(QKeyEvent* event) {
    int key = event->key();
    qint64 currentTime = QDateTime::currentMSecsSinceEpoch();

    if (key == key_down) {
        m_keyDownPressed = true;
    }

    // 检查是否双击
    if (checkForDoublePress(key, currentTime)) {
        doublePress(key);
    } else {
        singlePress(key);
    }

    event->accept();
}

void Player::keyReleaseEvent(QKeyEvent* event) {
    //int key = event->key();

    // 不重置按键状态，以便检测双击
    event->accept();
}

void Player::singlePress(int key) {
    if (key == key_left) {
        setX(x() - character->speed);
        character->moveBackward();
    } else if (key == key_right) {
        setX(x() + character->speed);
        character->moveForward();
    } else if (key == key_jump) {
        character->jump();
    } else if (key == key_down) {
        character->crouch();
    } else if (key == key_punch) {
        character->punch();
    } else if (key == key_kick) {
        character->kick();
    } else if (key == key_dodge) {
        character->dodge();
    }
}

void Player::doublePress(int key) {
    if (key == key_left) {
        setX(x() - character->speed * 2);
        character->fastMove();
    } else if (key == key_right) {
        setX(x() + character->speed * 2);
        character->fastMove();
    } else if (key == key_down) {
        character->crouch();
    }
}

void Player::endPlay() {
    clearFocus();
    setFlag(QGraphicsItem::ItemIsFocusable, false);
}

bool Player::isMyKey(int key) const {
    return key == key_right || key == key_left || key == key_down ||
           key == key_jump || key == key_kick || key == key_punch ||
           key == key_dodge;
}
