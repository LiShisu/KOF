// character.h
#ifndef CHARACTER_H
#define CHARACTER_H

#include <QGraphicsItem>
#include <QMovie>
#include <QTimer>
#include <QString>
#include <QHash>

enum class AnimationState {
    IDLE,
    WALK_FORWARD,
    WALK_BACKWARD,
    WALK_FAST,
    DODGE,
    JUMP,
    CROUCH,
    PUNCH,
    KICK,
    SPECIAL,
    HURT,
    DEFEAT,
    VICTORY
};

enum class FacingDirection {
    LEFT,
    RIGHT
};

class Character : public QGraphicsObject {
    Q_OBJECT
public:
    enum { Type = UserType + 1};
    Character(QString name, int health, int speed, int attackPower, QGraphicsItem *parent);
    virtual ~Character() override;

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    int type() const override;

    // Actions
    void moveForward();
    void moveBackward();
    void fastMove();
    void dodge();
    void jump();
    void crouch();
    void standUp();
    void punch();
    void kick();
    void special();
    void takeDamage(int damage);
    void defeat();
    void victory();

    // Getters/Setters
    QString getName() const { return name; }
    int getHealth() const { return health; }
    bool isAlive() const { return health > 0; }
    FacingDirection getFacingDirection() const { return facingDirection; }
    void setFacingDirection(FacingDirection direction) { facingDirection = direction; }
    void startActionTimer(int duration);
    void cancelActionTimer();

    // 状态标志改为私有，提供访问方法
    bool isAttacking() const { return currentState == AnimationState::PUNCH ||
                                      currentState == AnimationState::KICK ||
                                      currentState == AnimationState::SPECIAL; }
    bool isMoving() const { return currentState == AnimationState::WALK_FORWARD ||
                                   currentState == AnimationState::WALK_BACKWARD ||
                                   currentState == AnimationState::WALK_FAST; }
    bool isDodging() const { return currentState == AnimationState::DODGE; }
    bool isHurt() const { return currentState == AnimationState::HURT; }
    bool isDefeated() const { return currentState == AnimationState::DEFEAT; }
    bool isJumping() const { return jumpTimer != nullptr && jumpTimer->isActive(); }

    int attackPower;
    int speed;

    QString name;
    int health;
    int maxHealth;

    FacingDirection facingDirection;
    AnimationState currentState;

    QMovie* movie;
    QMap<AnimationState, QMovie*> animations;


    virtual void loadAnimations() = 0;
    void changeAnimationState(AnimationState newState);
    void resetToIdle();

private:
    int frameSpeed;
    int currentFrame;
    QTimer* jumpTimer;  // 专门用于跳跃计时
    QTimer* actionTimer; // 通用动作计时器
};

#endif // CHARACTER_H
