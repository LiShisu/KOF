#include "../characterH/character.h"
#include <QPainter>

Character::Character(QString name, int health, int speed, int attackPower, QGraphicsItem *parent):QGraphicsItem(parent)
{
    health=speed=attackPower=0;
    name=" ";
}

Character::~Character()
{
    /*
     * 编写清理资源的代码
     * 比如释放动态奉陪的内存，关闭文件句柄，接触信号与槽的连接等
     * */

}

QRectF Character:: boundingRect() const
{
    return QRectF(-35, -35, 70, 70);
}

void Character::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(option)
    Q_UNUSED(widget)
    painter->drawImage(boundingRect(),movie->currentImage());
}

void Character::update()
{

}
