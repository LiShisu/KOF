#ifndef KYO_H
#define KYO_H

#include "character.h"

class Kyo : public Character {
    Q_OBJECT // 添加 Q_OBJECT 宏
public:
    Kyo(QGraphicsItem *parent = nullptr);

protected:
    void loadAnimations() override;
};
#endif // KYO_H
