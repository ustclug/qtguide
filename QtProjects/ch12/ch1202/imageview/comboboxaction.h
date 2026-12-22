#ifndef COMBOBOXACTION_H
#define COMBOBOXACTION_H

#include <QObject>
#include <QWidgetAction>
#include <QComboBox>
#include <QStringList>

class ComboBoxAction : public QWidgetAction
{
    Q_OBJECT
public:
    explicit ComboBoxAction(QStringList listItems, int nDefaultIndex=0, QObject *parent = 0);
    ~ComboBoxAction();
    //改成公开可以获取
    QList<QWidget *> createdWidgets() const;

signals:
    //自定义触发信号，参数为 curIndex 当前序号
    void triggered(int curIndex);

    //自定义触发信号，参数为 curText 当前文本
    void triggered(QString curText);

public slots:
    //槽函数，用于同步所有父级容器的各个组合框显示序号，并触发信号
    void syncAllComboIndex(int nIndex);

protected:
    //创建自定义部件
    virtual QWidget *createWidget(QWidget *parent);
    //删除之前创建的部件
    virtual void deleteWidget(QWidget *widget);

    //保存组合框当前序号，同步后的唯一序号
    int m_nCurComboIndex;
    //所有组合框同步显示的条目列表
    QStringList m_listItems;
};

#endif // COMBOBOXACTION_H
