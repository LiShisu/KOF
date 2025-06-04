#ifndef SELECTSCENE_H
#define SELECTSCENE_H
#include "scene.h"
#include "../otherH/card.h"
#include "../otherH/hexgridlayout.h"
#include "../otherH/characterShow.h"
class SelectScene:public Scene{
    Q_OBJECT
public:
    SelectScene(QObject *parent = nullptr);
    ~SelectScene();
    QRectF boundingRect();
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget);
    void advance(int phase);
    //void onCardClicked(Card *card);
    QList<Card*> activeCards;//没用过？
private:
    HexGridLayout *m_layout;
    CharacterShow* m_charactershow;
};

#endif // SELECTSCENE_H
