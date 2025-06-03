#ifndef STARTSCENE_H
#define STARTSCENE_H
#include "scene.h"
class MainWindow;

class StartScene :  public Scene{
    Q_OBJECT
public:
    StartScene(QGraphicsView* view,QObject *parent = nullptr);
    void setPlayerName(QString name);

private:
    QString name;
    QGraphicsView* m_view; // 新增成员变量存储视图指针

};

#endif // STARTSCENE_H
