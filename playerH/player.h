#ifndef PLAYER_H
#define PLAYER_H
#include <QGraphicsItem>
#include "characterH/character.h"
#include "otherH/healthbar.h"

class Player : public QGraphicsObject{
    Q_OBJECT
public:
    Player(Character *character,QGraphicsItem *parent = nullptr);
    virtual ~Player();
    enum { Type = UserType + 2};//1-character,2-player;

    static Character* selectCharacter(QString name);
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    void advance(int phase) override;
    bool collidesWithItem(const QGraphicsItem *other, Qt::ItemSelectionMode mode) const override;

    int type() const override;

    virtual void singlePress(int key) = 0;
    virtual void doublePress(int key) = 0;

    void hurt(Player *other);
    void checkPosition();
    void checkHurt();
    void setHealthBar(HealthBar* healthbar);
    void takeDamage(int dmg);

    Character* character;

protected:
    bool isSingle;
    HealthBar* healthBar;
    QHash<int, qint64> m_keyPressTimes; // 存储按键码及对应时间戳（毫秒）
    const int DOUBLE_PRESS_THRESHOLD = 300; // 两次按键最大间隔（300ms）
};

#endif // PLAYER_H
