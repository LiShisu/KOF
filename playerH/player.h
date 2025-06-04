#ifndef PLAYER_H
#define PLAYER_H
#include <QGraphicsItem>
#include "characterH/character.h"
#include "otherH/healthbar.h"

class Player : public QGraphicsObject{
    Q_OBJECT
public:
    Player(Character *character,int key_right,int key_left,int key_down,int key_jump,int key_kick,int key_punch,int key_dodge,QGraphicsItem *parent = nullptr);
    Player(Character *character,QGraphicsItem *parent = nullptr);
    virtual ~Player();
    enum { Type = UserType + 2};//1-character,2-player;

    static Character* selectCharacter(QString name);
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    void advance(int phase) override;
    bool collidesWithItem(const QGraphicsItem *other, Qt::ItemSelectionMode mode) const override;

    int type() const override;

    void keyPressEvent(QKeyEvent* event) override;
    void keyReleaseEvent(QKeyEvent* event) override;

    void singlePress(int key);
    void doublePress(int key);

    void hurt(Player *other);
    void checkPosition();
    void checkHurt();
    void checkDirection();
    void setHealthBar(HealthBar* healthbar);
    void takeDamage(int dmg);

    virtual void endPlay();

    Character* character;
    HealthBar* healthBar;

protected:
    QHash<int, qint64> m_keyPressTimes; // 存储按键码及对应时间戳（毫秒）
    const int DOUBLE_PRESS_THRESHOLD = 300; // 两次按键最大间隔（300ms）
    int key_right,key_left,key_down,key_jump,key_kick,key_punch,key_dodge;

private:
    int attackCounter;
};

#endif // PLAYER_H
