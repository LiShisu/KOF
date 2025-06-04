// character.cpp
#include "characterH/character.h"
#include "qgraphicsscene.h"
#include <QPainter>

Character::Character(QString name, int health, int speed, int attackPower, QGraphicsItem *parent)
    : QGraphicsObject(parent), // 基类首先初始化
    attackPower(attackPower),
    speed(speed),
    name(name),
    health(health),
    maxHealth(health),
    frameSpeed(63),
    currentFrame(0)
{
    currentState = AnimationState::IDLE;
    facingDirection = FacingDirection::RIGHT;
    movie = nullptr;
    jumpTimer = nullptr;
    actionTimer = nullptr;
}

Character::~Character()
{
    qDeleteAll(animations);
    animations.clear();
    delete jumpTimer;
    delete actionTimer;
    //delete movie;
}

QRectF Character::boundingRect() const
{
    return QRectF(0, 0, 70, 150);
}

void Character::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(option)
    Q_UNUSED(widget)

    if (!movie) return;
    QPixmap cur = movie->currentPixmap();

    if (facingDirection == FacingDirection::LEFT) {
        cur = cur.transformed(QTransform().scale(-1, 1));
    }

    // 根据状态调整绘制位置
    switch(currentState) {
    case AnimationState::JUMP:
        painter->drawPixmap(QRect(-10, -150, 80, 300), cur);
        break;
    case AnimationState::HURT:
    case AnimationState::SPECIAL:
        painter->drawPixmap(QRect(-100, 0, 170, 150), cur);
        break;
    case AnimationState::PUNCH:
    case AnimationState::KICK:
        painter->drawPixmap(QRect(-70, 0, 140, 150), cur);
        break;
    case AnimationState::DODGE:
        painter->drawPixmap(QRect(-90, 0, 160, 150), cur);
        break;
    default:
        painter->drawPixmap(QRect(0, 0, 70, 150), cur);
    }
}

int Character::type() const {
    return Type;
}

void Character::startActionTimer(int duration) {
    cancelActionTimer();
    actionTimer = new QTimer(this); // 设置父对象为 this
    actionTimer->setSingleShot(true);
    connect(actionTimer, &QTimer::timeout, this, &Character::resetToIdle);
    actionTimer->start(duration);
}

void Character::cancelActionTimer() {
    if (actionTimer) {
        actionTimer->stop();
        delete actionTimer;
        actionTimer = nullptr;
    }
}

void Character::resetToIdle() {
    if (currentState != AnimationState::DEFEAT &&
        currentState != AnimationState::VICTORY) {
        changeAnimationState(AnimationState::IDLE);
    }
}

// ===== 动作实现 =====
void Character::moveForward()
{
    if (isMoving() || isAttacking() || isDodging() || isHurt() || isJumping()) return;
    changeAnimationState(AnimationState::WALK_FORWARD);
    startActionTimer(animations[AnimationState::WALK_FORWARD]->frameCount() * frameSpeed);
}

void Character::fastMove()
{
    if (isMoving() || isAttacking() || isDodging() || isHurt() || isJumping()) return;
    changeAnimationState(AnimationState::WALK_FAST);
    startActionTimer(animations[AnimationState::WALK_FAST]->frameCount() * frameSpeed);
}

void Character::moveBackward()
{
    if (isMoving() || isAttacking() || isDodging() || isHurt() || isJumping()) return;
    changeAnimationState(AnimationState::WALK_BACKWARD);
    startActionTimer(animations[AnimationState::WALK_BACKWARD]->frameCount() * frameSpeed);
}

void Character::dodge()
{
    if (isAttacking() || isDodging() || isHurt() || isJumping()) return;
    changeAnimationState(AnimationState::DODGE);
    startActionTimer(animations[AnimationState::DODGE]->frameCount() * frameSpeed);
}

void Character::jump()
{
    if (isAttacking() || isDodging() || isHurt()) return;

    if (!jumpTimer) {
        jumpTimer = new QTimer(this); // 设置父对象为 this
        jumpTimer->setSingleShot(true);
        connect(jumpTimer, &QTimer::timeout, [this]() {
            resetToIdle();
        });
    }

    changeAnimationState(AnimationState::JUMP);
    jumpTimer->start(animations[AnimationState::JUMP]->frameCount() * frameSpeed);
}

void Character::crouch()
{
    if (isAttacking() || isDodging() || isHurt() || isJumping()) return;
    changeAnimationState(AnimationState::CROUCH);
    startActionTimer(animations[AnimationState::CROUCH]->frameCount() * frameSpeed);
}

void Character::standUp()
{
    resetToIdle();
}

void Character::punch()
{
    if (isAttacking() || isDodging() || isHurt() || isJumping()) return;
    changeAnimationState(AnimationState::PUNCH);
    startActionTimer(animations[AnimationState::PUNCH]->frameCount() * frameSpeed);
}

void Character::kick()
{
    if (isAttacking() || isDodging() || isHurt() || isJumping()) return;
    changeAnimationState(AnimationState::KICK);
    startActionTimer(animations[AnimationState::KICK]->frameCount() * frameSpeed);
}

void Character::special()
{
    if (isAttacking() || isDodging() || isHurt() || isJumping()) return;
    changeAnimationState(AnimationState::SPECIAL);
    startActionTimer(animations[AnimationState::SPECIAL]->frameCount() * frameSpeed);
}

void Character::takeDamage(int damage)
{
    health -= damage;
    if (health <= 0) {
        defeat();
        return;
    }

    changeAnimationState(AnimationState::HURT);
    startActionTimer(animations[AnimationState::HURT]->frameCount() * frameSpeed);
}

void Character::victory()
{
    changeAnimationState(AnimationState::VICTORY);
    // 胜利动画不需要自动结束
}

void Character::defeat()
{
    changeAnimationState(AnimationState::DEFEAT);
    // 失败动画不需要自动结束
}

void Character::changeAnimationState(AnimationState newState) {
    if (currentState == newState) return;
    if (movie) movie->stop();

    currentState = newState;

    if (animations.contains(currentState)) {
        movie = animations[currentState];
        movie->start();
    }
}
