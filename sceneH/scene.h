#ifndef SCENE_H
#define SCENE_H
#include <QGraphicsScene>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QTimer>
#include <QMovie>
#include "playerH/player.h"
#include<QTimer>
#include<QMovie>
#include<QImage>

class Scene:public QGraphicsScene
{
    Q_OBJECT
public:
    explicit Scene(QObject *parent = nullptr);
    virtual ~Scene();
    virtual void setMap(QString url);
    void setSound(QString url,bool loop);

protected:
    QMovie *map;
    QMediaPlayer *sound;
    QAudioOutput *audioOutput;
    Player* player1;
    Player* player2;
};

#endif // SCENE_H
