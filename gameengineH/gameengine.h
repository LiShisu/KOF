#ifndef GAMEENGINE_H
#define GAMEENGINE_H

#include <QGraphicsScene>
#include <QGraphicsView>
#include <QTimer>
#include <QKeyEvent>
#include "../characterH/character.h"
/*
 * 做游戏的开始，暂停，继续和结束
 * */
class GameEngine : public QGraphicsView {
    Q_OBJECT

public:
    GameEngine(QWidget *parent = nullptr);
    ~GameEngine();

    void startGame();
    void pauseGame();
    void resumeGame();
    void endGame();

protected:
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;

/*私有槽函数声明*/
private slots:
    void updateGame();//定期更新游戏状态
    void checkCollisions();//检测碰撞情况

private:
    QGraphicsScene *scene;
    QTimer gameTimer;
    Character *player1;
    Character *player2;

    // Game state
    int roundTime;
    int currentRound;
    bool isPaused;

    // UI elements
    QGraphicsTextItem *timeDisplay;
    QGraphicsRectItem *player1HealthBar;
    QGraphicsRectItem *player2HealthBar;

    void setupScene();
    void createPlayers();
    void setupUI();
    void updateUI();
    void handleInput();
};

#endif

