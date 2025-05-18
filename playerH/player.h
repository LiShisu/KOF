#ifndef PLAYER_H
#define PLAYER_H
#include <QGraphicsItem>
#include "characterH/character.h"

class Player : public QGraphicsObject{
    Q_OBJECT
public:
    Player(Character *character,QGraphicsItem *parent = nullptr);
    ~Player() override;
    enum { Type = UserType + 2};//1-character,2-player;

    static Character* selectCharacter(QString name);
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    void advance(int phase) override;

    int type() const override;
    void keyPressEvent(QKeyEvent* event) override;
    void keyReleaseEvent(QKeyEvent* event) override;
    void singlePress(int key);
    void doublePress(int key);
    void attack(Player *other);
    void hurt(Player *other);
    void checkPosition();

private:
    bool isSingle;
    Character* character;
    QHash<int, qint64> m_keyPressTimes; // 存储按键码及对应时间戳（毫秒）
    const int DOUBLE_PRESS_THRESHOLD = 300; // 两次按键最大间隔（300ms）
};

#endif // PLAYER_H
