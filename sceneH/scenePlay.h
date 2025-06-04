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
    ~ScenePlay();
    void setPlayerCharacters(const QString &player1Name, const QString &player2Name);//QString map,
    void checkResult();

signals:
    void win();
    void lose();

private:
    QTimer* playTimer;

};

#endif // SCENEPLAY_H
