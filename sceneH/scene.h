#ifndef SCENE_H
#define SCENE_H
#include <QGraphicsScene>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QTimer>
#include <QMovie>
#include "playerH/player.h"
class Scene:public QGraphicsScene
{
    Q_OBJECT
public:
    explicit Scene(QObject *parent = nullptr);
    virtual ~Scene();
    void setMap(QString url);
    void setSound(QString url);
    void advance();
    void setPlayer1(QString name);
    void setPlayer2(QString name);
    void setAIPlayer(QString name);
protected:
    QMovie *map;
    QMediaPlayer *sound;
    QAudioOutput *audioOutput;
    QTimer *timer;
    Player* player1;
    Player* player2;
};

#endif // SCENE_H
