#ifndef USER1_H
#define USER1_H
#include "player.h"

class User1 : public Player{
    //Q_OBJECT
public:
    User1(Character *character,QGraphicsItem *parent = nullptr);

};

#endif // USER1_H
