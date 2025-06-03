#ifndef SCENEPLAY_H
#define SCENEPLAY_H
#include "scene.h"
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QTimer>
#include <QPixmap>

class ScenePlay:public Scene{
    Q_OBJECT
public:
     ScenePlay(QString map, QObject *parent = nullptr);//QString map,

};

#endif // SCENEPLAY_H
