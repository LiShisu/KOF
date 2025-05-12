#include "../characterH/kyo.h"
#include <QMovie>
Kyo::Kyo(QGraphicsItem* parent)
    : Character("Kyo",90,9,15,parent)
{
    loadAnimations();
}
void Kyo::loadAnimations()
{
     animations[AnimationState::IDLE] = new QMovie(":/images/character1.gif");
     animations[AnimationState::WALK_FORWARD] = new QMovie(":/images/character1.d.gif");
     animations[AnimationState::WALK_BACKWARD] = new QMovie(":/images/character1.a.gif");
     animations[AnimationState::PUNCH] = new QMovie(":/images/character1.j.gif");
     animations[AnimationState::CROUCH] = new QMovie(":/images/character1.k.gif");
     animations[AnimationState::JUMP] = new QMovie(":/images/character1.s.gif");
     animations[AnimationState::HURT] = new QMovie(":/images/character1.c.gif");
     animations[AnimationState::KICK] = new QMovie(":/images/character1.l.gif");
}

