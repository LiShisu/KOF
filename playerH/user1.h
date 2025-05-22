#ifndef USER1_H
#define USER1_H
#include "player.h"

class User1 : public Player{
    Q_OBJECT
public:
    User1(Character *character,QGraphicsItem *parent = nullptr);
    ~User1();

    void keyPressEvent(QKeyEvent* event) override;
    void keyReleaseEvent(QKeyEvent* event) override;
    void singlePress(int key) override;
    void doublePress(int key) override;

};

#endif // USER1_H
