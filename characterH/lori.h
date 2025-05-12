#ifndef LORI_H
#define LORI_H

#include "character.h"

class Lori : public Character {
public:
    Lori(QGraphicsItem *parent = nullptr);

protected:
    void loadAnimations() override;
};
#endif // LORI_H
