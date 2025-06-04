#include "mainwindow.h"
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), scene(nullptr)
{
    // 初始化地图和场景
    scene = new ScenePlay("hongkong", this);

    // 初始化视图
    view = new QGraphicsView(scene, this);
    view->setRenderHint(QPainter::Antialiasing);
    view->setCacheMode(QGraphicsView::CacheBackground);
    view->setViewportUpdateMode(QGraphicsView::BoundingRectViewportUpdate);
    view->setFixedSize(902, 602);

    connect(scene,&ScenePlay::win,this,&MainWindow::win);
    connect(scene,&ScenePlay::lose,this,&MainWindow::lose);

    // 创建按钮和界面
    setupUI();
}

MainWindow::~MainWindow()
{
    delete scene;
    delete view;
}

void MainWindow::setupUI()
{
    // 创建中心部件
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    // 创建按钮
    kyoButton = new QPushButton("选择 Kyo", this);
    ioriButton = new QPushButton("选择 Iori", this);

    connect(kyoButton, &QPushButton::clicked, this, &MainWindow::selectKyo);
    connect(ioriButton, &QPushButton::clicked, this, &MainWindow::selectIori);

    // 布局
    QVBoxLayout *layout = new QVBoxLayout;
    layout->addWidget(view);
    layout->addWidget(kyoButton);
    layout->addWidget(ioriButton);

    centralWidget->setLayout(layout);
}

void MainWindow::selectKyo()
{
    qDebug() << "选择了 Kyo";
    scene->setPlayerCharacters("kyo", "lori");
}

void MainWindow::selectIori()
{
    qDebug() << "选择了 Iori";
    scene->setPlayerCharacters("lori", "kyo");
}

void MainWindow::win(){
    //scene->deleteLater();
    //scene = nullptr;

    view->setScene(new QGraphicsScene(0, 0, 900, 600)); // 设置场景尺寸
    view->scene()->setBackgroundBrush(QPixmap(":/images/win.png"));
    //view->scene()->setSceneRect(0,0,900,600);

}

void MainWindow::lose(){
    //scene->deleteLater();
    //scene = nullptr;

    view->setScene(new QGraphicsScene(0, 0, 900, 600)); // 设置场景尺寸
    view->scene()->setBackgroundBrush(QPixmap(":/images/lose.png"));
    //view->scene()->setSceneRect(0,0,900,600);

}
