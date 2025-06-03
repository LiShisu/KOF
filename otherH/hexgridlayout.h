#ifndef HEXGRIDLAYOUT_H
#define HEXGRIDLAYOUT_H

#include <QObject>
#include <QMap>
#include <QPoint>
#include "card.h"
bool operator<(const QPoint &p1, const QPoint &p2);
//再头文件中声明，在源文件中定义，否则头文件的调佣会使得在多个源文件中出现

class HexGridLayout : public QObject
{
    Q_OBJECT
public:
    explicit HexGridLayout(QObject *parent = nullptr);

    void setHexagonSize(qreal size);
    void setGridSpacing(qreal spacing);
    void setColumns(int columns);
    int Columns();
   void addCharacter(const QString &name, const QString &imagePath, const QPoint &gridPos);

    void clear();
    void arrangeItems(QGraphicsScene *scene);


    QPointF gridToScene(const QPoint &gridPos) const;
signals:
    void cardSelected(Card* card);
protected:
    qreal m_hexSize;        // 六边形大小
    qreal m_spacing;        // 间距
    int m_columns;          // 列数

    struct CharacterData {
        QString name;
        QString imagePath;
        QPoint gridPos;
    };

    QMap<QPoint, CharacterData> m_characters;
    //它存储键值对并按键的升序排列。
};

#endif // HEXGRIDLAYOUT_H
