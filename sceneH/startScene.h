#ifndef STARTSCENE_H
#define STARTSCENE_H
#include "scene.h"
class MainWindow;

class StartScene :  public Scene{
    Q_OBJECT
public:
    StartScene(QObject *parent = nullptr);
    void setPlayerName(QString name);

private:
    QString name;

};

#endif // STARTSCENE_H
