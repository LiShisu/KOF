#ifndef SCENEPLAY_H
#define SCENEPLAY_H
#include "scene.h"
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QTimer>

class ScenePlay:public Scene{
    Q_OBJECT
public:
    ScenePlay(QString map, QObject *parent = nullptr);
    void setPlayerCharacters(const QString &player1Name, const QString &player2Name);//QString map,
};

#endif // SCENEPLAY_H

