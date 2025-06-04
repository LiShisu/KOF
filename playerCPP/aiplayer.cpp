// aiplayer.cpp
#include "playerH/aiplayer.h"
#include "qgraphicsscene.h"
#include <QRandomGenerator>
#include <cmath>

AIPlayer::AIPlayer(Character* character, QGraphicsItem* parent)
    : Player(character, parent) {
    aiTimer = new QTimer(this);
    connect(aiTimer, &QTimer::timeout, this, &AIPlayer::updateAI);
    aiTimer->start(300); // 每300ms决策一次
}

AIPlayer::~AIPlayer() {
    delete aiTimer;
}

Player* AIPlayer::findTarget() const {
    if (!scene()) return nullptr;

    QList<QGraphicsItem*> items = scene()->items();
    for (auto* item : std::as_const(items)) {
        Player* p = qgraphicsitem_cast<Player *>(item);
        if (p && p != this) {
            return p;
        }
    }
    return nullptr;
}

void AIPlayer::updateAI() {
    if (!scene()) return;

    // 如果角色正在执行动作，则跳过本次决策
    if (character->isAttacking() || character->isDodging() ||
        character->isHurt() || character->isJumping()) {
        return;
    }

    Player* target = findTarget();
    if (!target) return;

    qreal dx = target->x() - x();
    int dist = std::abs(dx);

    // 检查目标是否正在攻击
    bool targetAttacking = target->character->isAttacking();

    // 随机决策因子
    int decision = QRandomGenerator::global()->bounded(100);

    // 如果目标正在攻击且距离较近，有概率闪避
    if (targetAttacking && dist < 100 && decision < 30) {
        character->dodge();
        return;
    }

    // 近战范围内攻击
    if (dist < 80) {
        if (decision < 40) {
            character->punch();
        } else if (decision < 80) {
            character->kick();
        } else {
            character->special();
        }
    }
    // 中距离策略
    else if (dist < 150) {
        if (decision < 20) {
            character->jump();
        } else if (decision < 40) {
            character->dodge();
        } else {
            // 靠近玩家
            if (dx > 0) {
                setX(x() + character->speed);
                character->moveForward();
            } else {
                setX(x() - character->speed);
                character->moveBackward();
            }
        }
    }
    // 远距离策略
    else {
        if (decision < 30) {
            character->fastMove();
        } else {
            // 靠近玩家
            if (dx > 0) {
                setX(x() + character->speed);
                character->moveForward();
            } else {
                setX(x() - character->speed);
                character->moveBackward();
            }
        }
    }
}

void AIPlayer::endPlay() {
    Player::endPlay();
    aiTimer->stop();
    disconnect(aiTimer, &QTimer::timeout, this, &AIPlayer::updateAI);
}
