#include "mainwindow.h"
#include "characterH/kyo.h"
#include "sceneH/scenePlay.h"

#include <QMediaPlayer>
#include <QAudioOutput>
#include <QTime>
MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    scene=new ScenePlay("hongkong",this);
    view = new QGraphicsView(scene, this);
    view->resize(902, 602);
    view->setRenderHint(QPainter::Antialiasing);
    view->setCacheMode(QGraphicsView::CacheBackground);
    view->setViewportUpdateMode(QGraphicsView::BoundingRectViewportUpdate);

    view->show();
    Kyo *player1 = new Kyo();
    player1->setPos(200, 500);
    scene->addItem(player1);
}

MainWindow::~MainWindow()
{
    delete scene;
    delete view;
    view = nullptr;
    scene = nullptr;

}

void MainWindow::changeScene(QString map){
    qDebug() << "Scene changed";
    QGraphicsScene *oldScene = nullptr;
    if (view->scene())
        oldScene = view->scene();
    scene = new ScenePlay(map);
    view->setScene(scene);
    if (oldScene)
        oldScene->deleteLater();
}
