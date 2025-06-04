#include "characterH/kyo.h"
#include <QMovie>

Kyo::Kyo(QGraphicsItem* parent)
    : Character("Kyo",90,10,15,parent)
{
    loadAnimations();
    if (animations.contains(currentState)) {
        movie = animations[currentState];
        movie->start();
    }
}

void Kyo::loadAnimations()
{
    animations[AnimationState::IDLE] = new QMovie(":/images/Kyo_idle.gif");
    animations[AnimationState::WALK_FORWARD] = new QMovie(":/images/Kyo_walkforward.gif");
    animations[AnimationState::WALK_BACKWARD] = new QMovie(":/images/Kyo_walkbackward.gif");
    animations[AnimationState::WALK_FAST] = new QMovie(":/images/Kyo_walkfast.gif");
    //animations[AnimationState::WALK_BFAST] = new QMovie(":/images/Kyo_walkfast.gif");
    animations[AnimationState::PUNCH] = new QMovie(":/images/Kyo_punch.gif");
    animations[AnimationState::CROUCH] = new QMovie(":/images/Kyo_crouch.gif");
    animations[AnimationState::DODGE] = new QMovie(":/images/Kyo_dodge.gif");
    animations[AnimationState::JUMP] = new QMovie(":/images/Kyo_jump.gif");
    animations[AnimationState::HURT] = new QMovie(":/images/Kyo_hurt.gif");
    animations[AnimationState::KICK] = new QMovie(":/images/Kyo_kick.gif");
    animations[AnimationState::SPECIAL] = new QMovie(":/images/Kyo_special.gif");
    animations[AnimationState::DEFEAT] = new QMovie(":/images/Kyo_hurt.gif");
    animations[AnimationState::VICTORY] = new QMovie(":/images/Kyo_idle.gif");
}

