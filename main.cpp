#include "mainwindow.h"
//#include "gameengineH/gameengine.h"

#include <QApplication>

int main(int argc, char *argv[])
{

    QApplication app(argc, argv);
    MainWindow w;
    w.setFixedSize(900, 600);//不允许用户通过鼠标拖动改变窗口大小
    w.setWindowTitle("King");
    w.show();
    /*GameEngine game;
    game.show();
    game.startGame();
*/
    return app.exec();
}
