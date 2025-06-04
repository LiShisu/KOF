#include "mainwindow.h"
#include "sceneH/scenePlay.h"
#include "sceneH/selectScene.h"
#include "sceneH/startScene.h"
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QTime>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent),playWithAI(true)
{

    view = new QGraphicsView(this);
    view->resize(902, 602);
    view->setRenderHint(QPainter::Antialiasing);
    view->setCacheMode(QGraphicsView::CacheBackground);
    view->setViewportUpdateMode(QGraphicsView::BoundingRectViewportUpdate);
    scene = new StartScene(this);
    //开场
    view->setScene(scene);
    view->show();

}

MainWindow::~MainWindow()
{
    delete scene;
    delete view;
}

void MainWindow::win(){
    QGraphicsPixmapItem* bgItem = scene->addPixmap(QPixmap(":/images/win.png").scaled(900,600));
    bgItem->setPos(0,0);
    scene->setSound("qrc:/audio/KO.mp3",false);
}

void MainWindow::lose(){
    QGraphicsPixmapItem* bgItem = scene->addPixmap(QPixmap(":/images/lose.png").scaled(900,600));
    bgItem->setPos(0,0);
    scene->setSound("qrc:/audio/KO.mp3",false);
}
void MainWindow::changeScene(QString map){
    qDebug() << "Scene changed";//日志输出，调试时提示

    Scene* old = scene;

    // 创建新场景并关联到视图
    if (map == "select") {
        scene = new SelectScene(this);
    } else if (map == "start") {
        scene = new StartScene(this);
    }else{
        return;
    }

    old->deleteLater();
    old = nullptr;

    view->setScene(scene);
}

void MainWindow::setPlayWithAI(bool b){
    playWithAI = b;
}

void MainWindow::setPlayScene(QString map,QString player1,QString player2){
    scene = new ScenePlay(map,this);
    ScenePlay *t = qobject_cast<ScenePlay*>(scene);
    t->setPlayer1(player1);
    if(playWithAI)
        t->setAIPlayer(player2);
    else
        t->setPlayer2(player2);

    connect(t,&ScenePlay::win,this,&MainWindow::win);
    connect(t,&ScenePlay::lose,this,&MainWindow::lose);

    view->setScene(scene);
}
