#ifndef AIPLAYER_H
#define AIPLAYER_H
#include "playerH/player.h"
#include "otherH/healthbar.h"
#include <QTimer>
class AIPlayer : public Player {
    Q_OBJECT
public:
    AIPlayer(Character* character, QGraphicsItem* parent = nullptr);
    ~AIPlayer();
    void setHealthBar(HealthBar* healthBar);
    void takeDamage(int dmg);
private:
    QTimer* aiTimer;
    void makeDecision();
    HealthBar* healthBar;

public slots:
    void updateAI();
};

#endif // AIPLAYER_H
