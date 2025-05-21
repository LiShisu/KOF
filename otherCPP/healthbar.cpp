#include "otherH/healthbar.h"
#include <QBrush>

HealthBar::HealthBar(int maxHealth, QGraphicsItem* parent)
    : QGraphicsRectItem(parent), maxHealth(maxHealth), currentHealth(maxHealth)
{
    setRect(0, 0, 200, 20);
    setBrush(Qt::black);

    bar = new QGraphicsRectItem(this);
    bar->setRect(0, 0, 200, 20);
    bar->setBrush(Qt::red);

    label = new QGraphicsTextItem("HP", this);
    label->setPos(80, -20);
}

void HealthBar::setHealth(int health) {
    currentHealth = qMax(0, qMin(health, maxHealth));
    qreal ratio = static_cast<qreal>(currentHealth) / maxHealth;
    bar->setRect(0, 0, 200 * ratio, 20);
}

int HealthBar::getHealth() const {
    return currentHealth;
}
