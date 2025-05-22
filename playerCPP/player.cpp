#include "playerH/player.h"
#include "characterH/kyo.h"
#include "characterH/lori.h"
#include "qgraphicsscene.h"

Player::Player(Character* character,QGraphicsItem *parent):QGraphicsObject(parent){
    this->character=character;
    character->setParentItem(this);
    isSingle=false;

    setFlag(QGraphicsItem::ItemIsFocusable);// 允许通过点击或Tab获取焦点[2,6](@ref)
    setFocus();                       // 主动请求焦点[4](@ref)

}

Player::~Player(){
    delete character;
}

Character* Player::selectCharacter(QString name){
    if (name == "kyo")
        return new Kyo;
    else if (name == "lori")
        return new Lori;
    else return nullptr;
}

int Player::type() const{
    return Type;
}

QRectF Player::boundingRect() const {
    return character->boundingRect();
}

void Player::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget){
    Q_UNUSED(painter)
    Q_UNUSED(option)
    Q_UNUSED(widget)
}

void Player::advance(int phase){
    if (phase == 0) return;
    checkPosition();
    checkHurt();
}

void Player::hurt(Player *other){
    int attack = other->character->attackPower;
    character->takeDamage(attack);
    takeDamage(attack);
}

//与窗口边界进行位置检测
void Player::checkPosition(){
    if (y() > scene()->height()) {
        setY(400);

        // 边界检测
        if (x() < 0) {
            setX(100);
        } else if (x() > scene()->width()) {
            setX(600);
        }
    }
}

void Player::checkHurt(){
    QList<QGraphicsItem *> items = collidingItems();

    if (items.isEmpty()) return;

    Player *other = qgraphicsitem_cast<Player *>(items.at(0));
    if (!other->character->isAttacking) return;

    this->hurt(other);
}

//生命条
void Player::setHealthBar(HealthBar* bar) {
    healthBar = bar;
}

//受伤
void Player::takeDamage(int dmg) {
    if (healthBar) {
        int newHp = healthBar->getHealth() - dmg;
        healthBar->setHealth(newHp);
    }
}

//碰撞检测
bool Player::collidesWithItem(const QGraphicsItem *other, Qt::ItemSelectionMode mode) const{
    Q_UNUSED(mode)

    return other->type() == Player::Type && qFuzzyCompare(other->y(), y()) && qAbs(other->x() - x()) < 30;
}
