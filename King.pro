QT       += core gui
QT       += multimedia
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

#可执行文件名称为king
#项目模板类型是应用程序
TARGET = King
TEMPLATE = app

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    characterCPP/character.cpp \
    gameengineCPP/gameengine.cpp \
    main.cpp \
    mainwindow.cpp \
    otherCPP/map.cpp \
    otherCPP/other.cpp \
    sceneCPP/scene.cpp\
    otherCPP/scenePlay.cpp\
    sceneCPP/sceneplay.cpp


HEADERS += \
    characterH/character.h \
    characterH/kyo.h \
    characterH/lori.h \
    gameengineH/gameengine.h \
    mainwindow.h \
    otherH/map.h \
    otherH/other.h \
    sceneH/scene.h\
    sceneH/scenePlay.h


FORMS +=

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    audio.qrc \
    fonts.qrc \
    images.qrc

#指定应用程序的图标文件
RC_ICONS += \
    King.ico
