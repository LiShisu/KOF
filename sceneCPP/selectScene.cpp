#include "../sceneH/selectScene.h"
#include "../otherH/characterShow.h"

SelectScene::SelectScene(QObject *parent) : Scene(parent){
    QString background=":/images/select.png";
    setMap(background);
    // 创建布局管理器
    m_layout = new HexGridLayout;
    m_layout->setHexagonSize(45);
    m_layout->setGridSpacing(0.5);
    m_layout->setColumns(3);

    //setSceneRect(450,300,900,600);
    m_charactershow = new CharacterShow();
    /*
     * 指定父对象为当前场景
     * SelectScene 继承自 QGraphicsScene，而 QGraphicsScene 继承自 QObject 和 QGraphicsItem
     * 因此可以作为 CharacterShow 的父对象。
     */
    addItem(m_charactershow); // 将面板添加到场景中

    // 角色数据
    QStringList characterNames = {
        "kyo", "lori","待解锁"
    };

    // 加载角色到布局中
    int row = 0;
    int col = 0;
    const int maxCols = m_layout->Columns();

    foreach (const QString &name, characterNames) {

        QString imagePath = QString(":/images/characters/%1.png").arg(name.toLower());

        // 添加到布局
        m_layout->addCharacter(name, imagePath, QPoint(col, row));

        // 更新行列索引
        col++;
        if (col >= maxCols) {
            col = 0;
            row++;
        }
    }

    // 应用布局到场景, SelectScene 作为 QGraphicsScene 的子类，自身就是场景对象
    m_layout->arrangeItems(this);

    /*
    // 连接卡片点击信号
    foreach (QGraphicsItem *item, items()) {
        Card *card = qgraphicsitem_cast<Card*>(item);
        if (card) {
            connect(card, &Card::clicked, this, &SelectScene::onCardClicked);
        }
    }
*/

}
SelectScene::~SelectScene(){
     clear();
     delete m_layout;
}
/*
void SelectScene::onCardClicked(Card *card){
    // 计算面板显示位置（左侧留出空间）
    qreal targetX = 100; // 距离左侧20像素
    qreal targetY = 75;

    // 设置面板内容并从左侧滑入
    QString string=":/images/kyoshow.png";
    qDebug()<<card->name();
    QPixmap image(string);
    m_charactershow->setCharacterInfo(card->name(), image);
    m_charactershow->slideInFromLeft(targetX, targetY);
}
*/
