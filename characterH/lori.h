#ifndef LORI_H
#define LORI_H

#include "character.h"

class Lori : public Character {
    Q_OBJECT // 添加 Q_OBJECT 宏
public:
    Lori(QGraphicsItem *parent = nullptr);

protected:
    void loadAnimations() override;
};
#endif // LORI_H
