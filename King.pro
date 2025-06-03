QT       += core gui
QT       += multimedia
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    gameengineCPP/gameengine.cpp \
    main.cpp \
    mainwindow.cpp \
    otherCPP/basicButton.cpp \
    otherCPP/card.cpp \
    otherCPP/characterShow.cpp \
    otherCPP/hexagonitem.cpp \
    otherCPP/hexqridlayout.cpp \
    otherCPP/map.cpp \
    otherCPP/other.cpp \
    otherCPP/startButton.cpp \
    sceneCPP/scene.cpp \
    sceneCPP/sceneplay.cpp \
    sceneCPP/selectScene.cpp \
    sceneCPP/startscene.cpp

HEADERS += \
    characterH/character.h \
    characterH/kyo.h \
    characterH/lori.h \
    # gameengineH/gameengine.h \
    mainwindow.h \
    otherH/basicButton.h \
    otherH/card.h \
    otherH/characterShow.h \
    otherH/hexagonitem.h \
    otherH/hexgridlayout.h \
    otherH/map.h \
    otherH/other.h \
    otherH/startButton.h \
    sceneH/scene.h \
    sceneH/scenePlay.h \
    sceneH/selectScene.h \
    sceneH/startScene.h

FORMS +=

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    audio.qrc \
    fonts.qrc \
    images.qrc
