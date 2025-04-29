#ifndef KYO_H
#define KYO_H

#include "character.h"

class Kyo : public Character {
public:
    Kyo(QGraphicsItem *parent = nullptr);

protected:
    void loadAnimations() override;
    void specialMove(int moveId) override;
};

#endif // KYO_H
