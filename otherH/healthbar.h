#ifndef HEALTHBAR_H
#define HEALTHBAR_H

#include <QGraphicsRectItem>
#include <QGraphicsTextItem>

class HealthBar : public QGraphicsRectItem {
public:
    HealthBar(int maxHealth, QGraphicsItem* parent = nullptr);

    void setHealth(int health);
    int getHealth() const;

private:
    int maxHealth;
    int currentHealth;
    QGraphicsRectItem* bar;
    QGraphicsTextItem* label;
};

#endif // HEALTHBAR_H
