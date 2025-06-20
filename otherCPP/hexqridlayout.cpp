#include "otherH/card.h"
#include "otherH/hexgridlayout.h"
#include<QGraphicsScene>

bool operator<(const QPoint &p1, const QPoint &p2)
{
    if (p1.x() != p2.x())
        return p1.x() < p2.x();
    return p1.y() < p2.y();
}

HexGridLayout::HexGridLayout()
    :  m_hexSize(45), m_spacing(5), m_columns(2)
{
}

void HexGridLayout::setHexagonSize(qreal size)
{
    m_hexSize = size;
}

void HexGridLayout::setGridSpacing(qreal spacing)
{
    m_spacing = spacing;
}

void HexGridLayout::setColumns(int columns)
{
    m_columns = columns;
}

void HexGridLayout::addCharacter(const QString &name, const QString &imagePath,
                                 const QPoint &gridPos)
{
    CharacterData data;
    data.name = name;
    data.imagePath = imagePath;
    data.gridPos = gridPos;

    m_characters[gridPos] = data;
    /*
     *  QMap 的下标操作符 []
     *在 Qt 中，QMap<Key, Value> 的 [] 操作符有两种行为：
     *读取：如果键已存在，返回对应的值的引用。
     *写入：如果键不存在，自动插入一个默认构造的值，并返回其引用
     *检查 gridPos 是否已存在于 QMap 中。如果不存在，插入一个默认构造的 CharacterData（空值），并返回其引用；如果存在，直接返回对应值的引用。
     将 data 的值赋给这个引用。
     */
}

void HexGridLayout::clear()
{
    m_characters.clear();
}

void HexGridLayout::arrangeItems(QGraphicsScene *scene)
{
    if (!scene) return;

    // 先清除场景中已有的角色卡片
    QList<QGraphicsItem*> items = scene->items();
    foreach (QGraphicsItem *item, items) {
        if (dynamic_cast<Card*>(item)) {
            scene->removeItem(item);
            delete item;
        }
    }

    // 添加新的角色卡片
    qreal horizontalSpacing = m_hexSize * 1.6 + m_spacing; // 水平间距
    qreal verticalSpacing = m_hexSize * 1.85 + m_spacing;     // 垂直间距

    for (auto it = m_characters.keyBegin(); it != m_characters.keyEnd(); ++it)
    {
        CharacterData data = m_characters[*it];

        // 计算场景中的位置（交错排列，使六边形形成蜂窝状）
        qreal x = it->x() * horizontalSpacing;
        qreal y = it->y() * verticalSpacing;

        // 偶数列下移半个间距，形成交错效果
        if (it->x() % 2 == 1) {
            y += verticalSpacing / 2;
        }
        QString imagePath=":/images/"+data.name.toLower()+".jpg";
        Card *card = new Card(data.name, imagePath, m_hexSize);
        qDebug()<<data.imagePath;
        card->setPos(350+x, 270+y);
        scene->addItem(card);
/*
        connect(card, &Card::clicked, this, [this](Card *clickedCard) {
            qDebug() << "Character selected:" << clickedCard->name();
            emit cardSelected(clickedCard);
        });
*/
    }
}

//六边形网格布局中的坐标转换函数，将网格坐标（行列索引）映射到场景坐标（实际像素位置）
QPointF HexGridLayout::gridToScene(const QPoint &gridPos) const
{
    qreal horizontalSpacing = m_hexSize * 1.732 + m_spacing;
    qreal verticalSpacing = m_hexSize * 1.5 + m_spacing;

    qreal x = gridPos.x() * horizontalSpacing;
    qreal y = gridPos.y() * verticalSpacing;

    if (gridPos.x() % 2 == 1) {
        y += verticalSpacing / 2;
    }

    return QPointF(x, y);
}
int HexGridLayout::Columns()
{
    return m_columns;
}
