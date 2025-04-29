#ifndef LORI_H
#define LORI_H

#include "character.h"

class Iori : public Character {
public:
    Iori(QGraphicsItem *parent = nullptr);

protected:
    void loadAnimations() override;
    void specialMove(int moveId) override;
};
#endif // LORI_H
