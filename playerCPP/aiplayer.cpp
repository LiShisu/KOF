// ai/aiplayer.cpp
#include "playerH/aiplayer.h"
#include "qgraphicsscene.h"
#include <QRandomGenerator>
#include <cmath>

AIPlayer::AIPlayer(Character* character, QGraphicsItem* parent)
    : Player(character, parent) {
    aiTimer = new QTimer(this);
    connect(aiTimer, &QTimer::timeout, this, &AIPlayer::updateAI);
    aiTimer->start(500); // 每500ms决策一次
}

AIPlayer::~AIPlayer() {
    delete aiTimer;
}

void AIPlayer::updateAI() {
    if (!scene()) return;

    // 查找场景中另一个玩家（假设 player1 是玩家）
    QList<QGraphicsItem*> items = scene()->items();
    Player* target = nullptr;
    for (auto* item : std::as_const(items)) {
        Player* p = qgraphicsitem_cast<Player *>(item);
        if (p && p != this) {
            target = p;
            break;
        }
    }

    if (!target) return;

    qreal dx = target->x() - x();
    int dist = std::abs(dx);

    // 近战范围内攻击
    if (dist < 80) {
        if (QRandomGenerator::global()->bounded(2) == 0) {
            character->punch();
        } else {
            character->kick();
        }
    } else {
        // 靠近玩家
        if (dx > 0)
            setX(x() + character->speed), character->moveForward();
        else
            setX(x() - character->speed), character->moveBackward();
    }
}

void AIPlayer::endPlay(){
    aiTimer->stop();
    disconnect(aiTimer, &QTimer::timeout, this, &AIPlayer::updateAI);
}
