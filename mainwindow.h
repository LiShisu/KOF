#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsView>
#include "sceneH/scenePlay.h"

class QPushButton;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void selectKyo();
    void selectIori();

private:
    ScenePlay *scene;
    QGraphicsView *view;

    QPushButton *kyoButton;
    QPushButton *ioriButton;

    void setupUI();
};

#endif // MAINWINDOW_H

