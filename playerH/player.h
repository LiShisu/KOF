#ifndef PLAYER_H
#define PLAYER_H
#include <QGraphicsItem>
#include "characterH/character.h"

class Player : public QGraphicsItem{
public:
    Player(Character* character,QGraphicsItem *parent = nullptr);
    ~Player();
    enum { Type = UserType + 2};//1-character,2-player;
    int type() const override;
    void keyPressEvent(QKeyEvent* event) override;
    void keyReleaseEvent(QKeyEvent* event) override;

private:
    Character* character;
};

#endif // PLAYER_H
