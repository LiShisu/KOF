#ifndef USER2_H
#define USER2_H
#include "player.h"

class User2 : public Player{
    //Q_OBJECT
public:
    User2(Character *character,QGraphicsItem *parent = nullptr);

};
#endif // USER2_H
