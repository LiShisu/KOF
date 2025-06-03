#ifndef AIPLAYER_H
#define AIPLAYER_H
#include "playerH/player.h"
#include <QTimer>
class AIPlayer : public Player {
    Q_OBJECT
public:

    AIPlayer(Character* character, QGraphicsItem* parent = nullptr);
    ~AIPlayer();
    void endPlay() override;

private:
    QTimer* aiTimer;
    void makeDecision();

public slots:
    void updateAI();
};

#endif // AIPLAYER_H
