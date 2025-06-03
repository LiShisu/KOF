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
    isDodge = false;
    isHurt = false;
    movie = nullptr;
    isDefeat = false;
    isFast = false;

    frameSpeed = 63;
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

    if (isJumping)
        painter->drawPixmap(QRect(-10, -150, 80, 300), cur);
    else if (isHurt)
        painter->drawPixmap(QRect(-100, 0, 170, 150), cur);
    else if (isAttacking)
        painter->drawPixmap(QRect(-70, 0, 140, 150), cur);
    else if (isDodge)
        painter->drawPixmap(QRect(-90, 0, 160, 150), cur);
    else
        painter->drawPixmap(QRect(0, 0, 70, 150), cur);
}
int Character::type() const{
    return Type;
}
/*
void Character::advance(int phase)
{
    if (phase == 0) return;
    //advancePosition();
    //update();
}
*/
void Character::moveForward()
{
    if (isRunning) return;
    if (isHurt) return;
    if(!isJumping&&!isCrouching)
    {
        isRunning = true;
        changeAnimationState(AnimationState::WALK_FORWARD);
        QTimer::singleShot(animations[AnimationState::WALK_FORWARD]->frameCount() * frameSpeed, [this](){
            changeAnimationState(AnimationState::IDLE);
            isRunning = false;
        });
    }
}
void Character::fastMove(){
    if (isFast) return;
    if (isHurt) return;
    if(!isJumping&&!isCrouching)
    {
        isFast = true;
        changeAnimationState(AnimationState::WALK_FAST);
        QTimer::singleShot(animations[AnimationState::WALK_FAST]->frameCount() * frameSpeed, [this](){
            isFast = false;
            changeAnimationState(AnimationState::IDLE);
        });
    }
}
void Character::moveBackward(){
    if (isRunning) return;
    if (isHurt) return;
    if(!isJumping&&!isCrouching){
        changeAnimationState(AnimationState::WALK_BACKWARD);
        QTimer::singleShot(animations[AnimationState::WALK_BACKWARD]->frameCount() * frameSpeed, [this](){
            changeAnimationState(AnimationState::IDLE);
            isRunning = false;
        });
    }
}
void Character::dodge(){
    if (isHurt) return;
    if(!isJumping&&!isCrouching)
    {
        isDodge = true;
        changeAnimationState(AnimationState::DODGE);
        QTimer::singleShot(animations[AnimationState::DODGE]->frameCount() * frameSpeed, [this](){
            changeAnimationState(AnimationState::IDLE);
            isDodge = false;
        });
    }
}
void Character::jump(){
    if (isHurt) return;
    if(isOnGround){
        //velocity.setY(y()-speed);
        isJumping=true;
        isOnGround=false;
        changeAnimationState(AnimationState::JUMP);
        speed = 100;
        QTimer::singleShot(animations[AnimationState::JUMP]->frameCount() * frameSpeed, [this](){
            isJumping = false;
            isOnGround = true;
            changeAnimationState(AnimationState::IDLE);
            speed =10;
        });
    }
}
void Character::crouch(){
    if(isCrouching) return;
    if (isHurt) return;
    if(!isJumping){
        isCrouching = true;
        changeAnimationState(AnimationState::CROUCH);
        QTimer::singleShot(animations[AnimationState::CROUCH]->frameCount() * frameSpeed, [this](){
            isCrouching = false;
            changeAnimationState(AnimationState::IDLE);
        });
    }
}
void Character::standUp(){
    isCrouching=false;
    isJumping=false;
    isRunning=false;
    changeAnimationState(AnimationState::IDLE);
}
void Character::punch(){
    if (isHurt) return;
    if(!isAttacking){
        isAttacking=true;
        changeAnimationState(AnimationState::PUNCH);
        QTimer::singleShot(animations[AnimationState::PUNCH]->frameCount() * frameSpeed, [this](){
            isAttacking = false;
            changeAnimationState(AnimationState::IDLE);
        });
    }
}
void Character::kick(){
    if (isHurt) return;
    if(!isAttacking){
        isAttacking=true;
        changeAnimationState(AnimationState::KICK);
        QTimer::singleShot(animations[AnimationState::KICK]->frameCount() * frameSpeed, [this](){
            isAttacking = false;
            changeAnimationState(AnimationState::IDLE);
        });
    }
}
void Character::special(){
    changeAnimationState(AnimationState::SPECIAL);
}
void Character::takeDamage(int damage){
    health=health-damage;
    if(health<=0)
    {
        defeat();
        return;
    }
    if (isHurt) return;
    isHurt = true;
    changeAnimationState(AnimationState::HURT);
    QTimer::singleShot(animations[AnimationState::HURT]->frameCount() * frameSpeed, [this](){
        isHurt = false;
        changeAnimationState(AnimationState::IDLE);
    });
}
void Character::victory(){
    changeAnimationState(AnimationState::VICTORY);
}
void Character::defeat(){
    isDefeat = true;
    changeAnimationState(AnimationState::DEFEAT);
    QTimer::singleShot(animations[AnimationState::DEFEAT]->frameCount() * frameSpeed, [this](){
        movie->stop();
    });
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
