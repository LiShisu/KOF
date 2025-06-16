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
    ScenePlay(QString map, QObject *parent = nullptr);
    ~ScenePlay();
    void setPlayerCharacters(const QString &player1Name, const QString &player2Name);//QString map,
    void checkResult();
    void setPlayer1(QString name);
    void setPlayer2(QString name);
    void setAIPlayer(QString name);
    void mapMovie();

signals:
    void win();
    void lose();

protected:
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;

private:
    QTimer* playTimer;
    QTimer* backgroundTimer;

};

#endif // SCENEPLAY_H
