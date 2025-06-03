#include "mainwindow.h"
#include "sceneH/scenePlay.h"
#include "sceneH/startScene.h"
#include "sceneH/selectScene.h"
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QTime>
MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{

    view = new QGraphicsView(this);
    view->resize(902, 602);
    view->setRenderHint(QPainter::Antialiasing);
    view->setCacheMode(QGraphicsView::CacheBackground);
    view->setViewportUpdateMode(QGraphicsView::BoundingRectViewportUpdate);
    scene = new StartScene(view,this);
    //开场
    view->setScene(scene);
    view->show();
}

MainWindow::~MainWindow()
{
    delete scene;
    delete view;
    view = nullptr;
    scene = nullptr;

}

void MainWindow::changeScene(QString map){
    qDebug() << "Scene changed";//日志输出，调试时提示
    // 安全释放旧场景
    if (scene) {
        view->setScene(nullptr); // 断开旧场景与视图的关联
        delete scene; // 直接删除旧场景（Qt 场景会自动管理子项）
        scene = nullptr;
    }

    // 创建新场景并关联到视图
    if (map == "select") {
        scene = new SelectScene(view, this); // 传递视图指针
    } else if (map == "start") {
        scene = new StartScene(view, this); // 假设 StartScene 也需要视图指针
    }
    if (scene) {
        view->setScene(scene);
        //view->fitInView(scene->itemsBoundingRect(), Qt::KeepAspectRatio); // 统一调整视图
    }
}
