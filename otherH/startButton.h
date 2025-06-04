#ifndef STARTBUTTON_H
#define STARTBUTTON_H
#include "basicButton.h"



class StartButton:public BasicButton{
public:
    StartButton(bool b);//true,play with AI;false, play with other

   void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
   //void mouseReleaseEvent(QGraphicsSceneMouseEvent* event) override;
  void hoverEnterEvent(QGraphicsSceneHoverEvent* event) override;
   void hoverLeaveEvent(QGraphicsSceneHoverEvent* event) override;

private:
   bool playWithAI;

};

#endif // STARTBUTTON_H
