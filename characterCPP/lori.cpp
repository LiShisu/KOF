#include "../characterH/lori.h"
#include <QMovie>

Lori::Lori(QGraphicsItem* parent)
    : Character("Iori",100,8,10,parent)
{
    loadAnimations();
    if (animations.contains(currentState)) {
        movie = animations[currentState];
        movie->start();
    }
}

void Lori::loadAnimations()
{
    animations[AnimationState::IDLE] = new QMovie(":/images/Lori_idle.gif");
    animations[AnimationState::WALK_FORWARD] = new QMovie(":/images/Lori_walkforward.gif");
    animations[AnimationState::WALK_BACKWARD] = new QMovie(":/images/Lori_walkbackward.gif");
    animations[AnimationState::WALK_FAST] = new QMovie(":/images/Lori_walkfast.gif");
    //animations[AnimationState::WALK_BFAST] = new QMovie(":/images/Kyo_walkfast.gif");
    animations[AnimationState::PUNCH] = new QMovie(":/images/Lori_punch.gif");
    animations[AnimationState::CROUCH] = new QMovie(":/images/Lori_crouch.gif");
    animations[AnimationState::DODGE] = new QMovie(":/images/Lori_dodge.gif");
    animations[AnimationState::JUMP] = new QMovie(":/images/Lori_jump.gif");
    animations[AnimationState::HURT] = new QMovie(":/images/Lori_hurt.gif");
    animations[AnimationState::KICK] = new QMovie(":/images/Lori_kick.gif");
    animations[AnimationState::SPECIAL] = new QMovie(":/images/Lori_special.gif");
    animations[AnimationState::DEFEAT] = new QMovie(":/images/Lori_hurt.gif");
    animations[AnimationState::VICTORY] = new QMovie(":/images/Lori_idle.gif");
}
