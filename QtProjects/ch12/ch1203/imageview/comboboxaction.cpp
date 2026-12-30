#include "comboboxaction.h"
#include <QDebug>

ComboBoxAction::ComboBoxAction(QStringList listItems, int nDefaultIndex, QObject *parent)
    : QWidgetAction(parent)
{
    m_listItems = listItems;
    int nCount = listItems.count();
    if( (nDefaultIndex >= 0) && (nDefaultIndex < nCount) )
    {
        //合法序号
        m_nCurComboIndex = nDefaultIndex; //保存序号
    }
    else
    {
        //非法序号，就用 -1
        m_nCurComboIndex = -1;
    }
}

ComboBoxAction::~ComboBoxAction()
{

}

//改成公开可以获取
QList<QWidget *> ComboBoxAction::createdWidgets() const
{
    //基类函数有实现好的功能，直接返回创建好的列表
    return QWidgetAction::createdWidgets();
}

//创建自定义部件
QWidget *ComboBoxAction::createWidget(QWidget *parent)
{
    //parent 就是新建部件显示的父级容器，如工具栏或菜单
    //基类的 createWidget() 是空白，必须自己实现
    QComboBox *pCombo = new QComboBox(parent);
    //固定添加组合框内容
    pCombo->addItems(m_listItems);
    //默认序号
    pCombo->setCurrentIndex(m_nCurComboIndex);
    //对象名
    if( parent != NULL )
    {
        pCombo->setObjectName(tr("ComboBoxIn_") + parent->objectName());
    }

    //提前做好多个组合框同步的设置
    connect(pCombo, SIGNAL(currentIndexChanged(int)),
            this, SLOT(syncAllComboIndex(int)) );

    //返回新部件
    return pCombo;
}

//删除之前创建的部件
void ComboBoxAction::deleteWidget(QWidget *widget)
{
    //基类函数有实现好的功能，直接用基类的
    QWidgetAction::deleteWidget(widget);
}

//槽函数，用于同步所有父级容器的各个组合框显示序号，并触发信号
void ComboBoxAction::syncAllComboIndex(int nIndex)
{
    //获取所有已创建的组合框，这个槽函数做所有组合框显示同步并触发信号
    QList<QWidget *> listWids = createdWidgets();
    //计数
    int nCount = listWids.count();
    if( nCount < 1 ) //没有新建好的部件
    {
        return;
    }
    //判断参数序号与成员变量序号是否一致，在不一致的时候触发信号
    if( nIndex != m_nCurComboIndex )
    {
        //保存新序号，成员序号变动时一次性触发信号，避免重复发信号
        m_nCurComboIndex = nIndex;
        //打印信息
        qDebug()<<endl<<"***syncAllComboIndex(): "<<sender()<<m_nCurComboIndex;

        //触发两个信号
        emit triggered(m_nCurComboIndex);
        if( (m_nCurComboIndex>=0)  && (m_nCurComboIndex<m_listItems.count()) )
        {
            //序号合法才能触发文本
            emit triggered( m_listItems[m_nCurComboIndex] );
        }
    }
    //打印信息
    qDebug()<<"syncAllComboIndex() from sender: "<<sender()<<nIndex;

    //用于循环同步
    QComboBox * pCurCombo = NULL; //组合框指针
    //循环处理
    for(int i=0; i<nCount; i++)
    {
        //转换指针
        pCurCombo = qobject_cast<QComboBox *>(listWids[i]);
        if(pCurCombo->currentIndex() != nIndex) //对于不同步的组合框，该序号同步
        {
            //同步前阻塞信号触发，避免各个组合框死循环互相触发变动信号
            //避免多个组合框之间互相触发变动信号，反复调用 syncAllComboIndex()
            pCurCombo->blockSignals(true);
            //设置新序号
            pCurCombo->setCurrentIndex(nIndex);
            //恢复信号触发
            pCurCombo->blockSignals(false);
        }
    }
    return;
}
