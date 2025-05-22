#include "../characterH/character.h"
#include "qgraphicsscene.h"
#include <QPainter>

Character::Character(QString name, int health, int speed, int attackPower, QGraphicsItem *parent)
    :  QGraphicsItem(parent), isAttacking(false), isJumping(false), isCrouching(false),
    attackPower(attackPower), speed(speed), name(name), health(health),
    maxHealth(health), currentFrame(0)
{
    currentState = AnimationState::IDLE;
    facingDirection = FacingDirection::RIGHT;
    isOnGround = true;
    isRunning = false;
    //animationTimer->setInterval(100);
    /*
    connect(animationTimer, &QTimer::timeout, this,[this](){
        currentFrame = (currentFrame + 1) % animations[currentState]->frameCount();
        update();
    });
*/
    //animationTimer->start();

    // 初始化物理属性
    //velocity = QPointF(100,400);
    movie = nullptr;
}

Character::~Character()
{
    //delete animationTimer;
    /*
     * 编写清理资源的代码
     * 比如释放动态奉陪的内存，关闭文件句柄，接触信号与槽的连接等
     * */
    //delete movie;
    qDeleteAll(animations);
    //for (auto it=animations.begin();it!=animations.end();++it){
        //delete it.value();
    //}
    animations.clear();

}

QRectF Character:: boundingRect() const
{
    return QRectF(0, 0, 70, 150);
}

void Character::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(option)
    Q_UNUSED(widget)
    // 获取当前动画的帧并绘制
    if (movie == nullptr) return;
    QPixmap cur = movie->currentPixmap();

    //QPixmap frame = currentMovie->currentPixmap().scaled(100, 150, Qt::KeepAspectRatio);
    if (facingDirection == FacingDirection::LEFT) {
        cur = cur.transformed(QTransform().scale(-1, 1)); // 水平翻转
    }
    if (!isJumping)
        painter->drawPixmap(QRect(0, 0, 70, 150), cur);
    else
        painter->drawPixmap(QRect(-70, -150, 140, 300), cur);
}
int Character::type() const{
    return Type;
}
void Character::advance(int phase)
{
    if (phase == 0) return;
    //advancePosition();
    update();
}
void Character::moveForward()
{
    if (isRunning) return;
    if(!isJumping&&!isCrouching)
    {
        isRunning = true;
        changeAnimationState(AnimationState::WALK_FORWARD);
    }
}
void Character::fastMove(){
    if(!isJumping&&!isCrouching)
    {
        changeAnimationState(AnimationState::WALK_FAST);
    }
}
void Character::moveBackward()
{
    if(!isJumping&&!isCrouching){
        changeAnimationState(AnimationState::WALK_BACKWARD);
    }
}
void Character::dodge(){
    if(!isJumping&&!isCrouching)
    {
        changeAnimationState(AnimationState::DODGE);
        QTimer::singleShot(animations[AnimationState::DODGE]->frameCount() * 33, [this](){
            changeAnimationState(AnimationState::IDLE);
        });
    }
}
void Character::jump(){
    if(isOnGround){
        //velocity.setY(y()-speed);
        isJumping=true;
        isOnGround=false;
        changeAnimationState(AnimationState::JUMP);
        speed = 100;
        QTimer::singleShot(animations[AnimationState::JUMP]->frameCount() * 33, [this](){
            isJumping = false;
            isOnGround = true;
            changeAnimationState(AnimationState::IDLE);
            speed =10;
        });
    }
}
void Character::crouch(){
    if(!isJumping){
        changeAnimationState(AnimationState::CROUCH);
    }
}
void Character::standUp(){
    isCrouching=false;
    isJumping=false;
    isRunning=false;
    changeAnimationState(AnimationState::IDLE);
}
void Character::punch(){
    if(!isAttacking){
        isAttacking=true;
        changeAnimationState(AnimationState::PUNCH);
        QTimer::singleShot(animations[AnimationState::PUNCH]->frameCount() * 33, [this](){
            isAttacking = false;
            changeAnimationState(AnimationState::IDLE);
        });
    }
}
void Character::kick(){
    if(!isAttacking){
        isAttacking=true;
        changeAnimationState(AnimationState::KICK);
        QTimer::singleShot(animations[AnimationState::KICK]->frameCount() * 33, [this](){
            isAttacking = false;
            changeAnimationState(AnimationState::IDLE);
        });
    }
}
void Character::special(){
    changeAnimationState(AnimationState::SPECIAL);
}
void Character::takeDamage(int damage){
    health=qMax(0,health-damage);
    changeAnimationState(AnimationState::HURT);
    if(health<=0)
    {
        defeat();
    }
}
void Character::victory(){
    changeAnimationState(AnimationState::VICTORY);
}
void Character::defeat(){
    changeAnimationState(AnimationState::DEFEAT);
}
void Character::changeAnimationState(AnimationState newState) {
    if (currentState == newState) return;

    movie->stop();

    currentState = newState;

    if (animations.contains(currentState)) {
        movie = animations[currentState];
        movie->start();
    }
}

/*
void Character::advancePosition() {
    parentItem()->setPos(velocity.x(), velocity.y());
    //setPos(x() + velocity.x(), y());

    //velocity.setY(velocity.y() + 0.5);
    //setPos(x(), y() + velocity.y());


    if (y() > scene()->height()) {
        setY(scene()->height() - boundingRect().height());
        velocity.setY(0);
        isOnGround = true;
        isJumping = false;
        if (currentState == AnimationState::JUMP) {
            changeAnimationState(AnimationState::IDLE);
        }

        // 边界检测
        if (x() < 0) {
            setX(0);
        } else if (x() > scene()->width()) {
            setX(scene()->width() - boundingRect().width());
        }
    }

}
*/
