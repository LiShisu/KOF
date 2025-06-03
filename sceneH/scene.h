#ifndef SCENE_H
#define SCENE_H
#include <QGraphicsScene>
#include <QMediaPlayer>
#include <QAudioOutput>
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
    void setSound(QString url);
     void advance();
protected:
    QMovie *map;
    QMediaPlayer *sound;
    QAudioOutput *audioOutput;
    QTimer *timer;
    QPixmap *pixmap;
};

#endif // SCENE_H
