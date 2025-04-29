#ifndef SCENE_H
#define SCENE_H
#include <QGraphicsScene>
#include<QMediaPlayer>
#include <QAudioOutput>
#include<QTimer>
class Scene:public QGraphicsScene
{
    Q_OBJECT
public:
    explicit Scene(QObject *parent = nullptr);
    virtual ~Scene();
    void setMap(QString url);
    void setSound(QString url);
protected:
    QPixmap *map;
    QMediaPlayer *sound;
    QAudioOutput *audioOutput;
    QTimer *timer;
};

#endif // SCENE_H
