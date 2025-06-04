#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsView>
#include "sceneH/scene.h"

class QPushButton;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void changeScene(QString map);
    void setPlayScene(QString map,QString player1,QString player2);
    void setPlayWithAI(bool b);

private slots:
    //void selectKyo();
    //void selectIori();
    void win();
    void lose();

private:
    Scene *scene;
    QGraphicsView *view;

    QPushButton *kyoButton;
    QPushButton *ioriButton;
    bool playWithAI;
};

#endif // MAINWINDOW_H

