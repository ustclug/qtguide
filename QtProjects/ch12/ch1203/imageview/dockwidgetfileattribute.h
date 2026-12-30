#ifndef DOCKWIDGETFILEATTRIBUTE_H
#define DOCKWIDGETFILEATTRIBUTE_H

#include <QDockWidget>

namespace Ui {
class DockWidgetFileAttribute;
}

class DockWidgetFileAttribute : public QDockWidget
{
    Q_OBJECT

public:
    explicit DockWidgetFileAttribute(QWidget *parent = 0);
    ~DockWidgetFileAttribute();

public slots:
    //根据主窗口图片变化的信号，更新文件属性信息
    void updateFileAttrInfo(const QImage& curImg, const bool bCurImgChanged,
                                const QString& strFileName);

    //清除图片信息
    void clearImgFileInfo();

private:
    Ui::DockWidgetFileAttribute *ui;
};

#endif // DOCKWIDGETFILEATTRIBUTE_H
