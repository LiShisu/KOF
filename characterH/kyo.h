#ifndef KYO_H
#define KYO_H

#include "character.h"

class Kyo : public Character {
public:
    Kyo(QGraphicsItem *parent = nullptr);
    //void initialize();

protected:
    void loadAnimations() override;
};

#endif // KYO_H
