#include "../characterH/lori.h"
#include <QMovie>
Iori::Iori(QGraphicsItem* parent)
    : Character("Iori",100,8,10,parent)
{
    loadAnimations();
}
void Iori::loadAnimations()
{
    animations[AnimationState::IDLE] = new QMovie(":/images/character2.gif");
    animations[AnimationState::WALK_FORWARD] = new QMovie(":/images/character2.d.gif");
    animations[AnimationState::WALK_BACKWARD] = new QMovie(":/images/character2.a.gif");
    animations[AnimationState::PUNCH] = new QMovie(":/images/character2.j.gif");
    animations[AnimationState::CROUCH] = new QMovie(":/images/character2.k.gif");
    animations[AnimationState::JUMP] = new QMovie(":/images/character2.s.gif");
    animations[AnimationState::HURT] = new QMovie(":/images/character2.c.gif");
    animations[AnimationState::KICK] = new QMovie(":/images/character2.l.gif");
    animations[AnimationState::VICTORY] = new QMovie(":/images/character2.v.gif");
}
