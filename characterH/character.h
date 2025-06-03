#ifndef CHARACTER_H
#define CHARACTER_H
/*
 * <QPixmap>用于处理图像，可加载，显示和操作图像数据,用于加载静态图像
 * QHash用于储存键值对，能快速通过键查找值
 * */
#include <QGraphicsItem>
//#include <QPixmap>
#include <QMovie>
#include <QTimer>
#include <QString>
#include <QHash>

/*
 * 记录角色当前的动画状态
 * IDLE空闲状态
 * CROUCH蹲
 * PUNCH出拳
 * KICK踢
 * */
enum class AnimationState {
    IDLE,
    WALK_FORWARD,
    WALK_BACKWARD,
    WALK_FAST,
    //WALK_BFAST,
    DODGE,//闪避
    JUMP,
    CROUCH,
    PUNCH,
    KICK,
    SPECIAL,
    HURT,
    DEFEAT,
    VICTORY
};
/*
 * 表示角色朝向方向
 * */
enum class FacingDirection {
    LEFT,
    RIGHT
};

class Character : public QGraphicsItem {
public:
    enum { Type = UserType + 1};//1-character;
    Character(QString name, int health, int speed, int attackPower, QGraphicsItem *parent);
    virtual ~Character() override;

    // QGraphicsItem overrides
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    //void advance(int phase) override;

    // Game loop update
    //void update();

    // Actions
    //void normal();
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
    // Handle collisions
    //virtual void advancePosition();

    // Getters/Setters
    QString getName() const { return name; }
    int getHealth() const { return health; }
    //int getAttackPower() const { return attackPower; }
    bool isAlive() const { return health > 0; }
    FacingDirection getFacingDirection() const { return facingDirection; }
    void setFacingDirection(FacingDirection direction) { facingDirection = direction; }

    int type() const override;

    bool isAttacking;
    bool isJumping;
    bool isCrouching;
    bool isRunning;
    bool isDodge;
    bool isHurt;
    bool isDefeat;
    bool isFast;
    int attackPower;
    int speed;
protected:
    // Character properties
    QString name;
    int health;
    int maxHealth;

    FacingDirection facingDirection;
    AnimationState currentState;

    QMovie* movie;

    // Animation system,哈希表键位角色动画状态，值为gif动图
    QMap<AnimationState, QMovie*> animations;
    int currentFrame;
    //QTimer* animationTimer;

    // Physics
    //QPointF velocity;//位置
    bool isOnGround;

    // Load character specific animations
    virtual void loadAnimations() = 0;
    void changeAnimationState(AnimationState newState);

private:
    int frameSpeed;

};
#endif // CHARACTER_H
