#ifndef DOCKWIDGETTHUMB_H
#define DOCKWIDGETTHUMB_H

#include <QDockWidget>
#include <QResizeEvent>
namespace Ui {
class DockWidgetThumb;
}

class DockWidgetThumb : public QDockWidget
{
    Q_OBJECT

public:
    explicit DockWidgetThumb(QWidget *parent = 0);
    ~DockWidgetThumb();

public slots:
    //根据主窗口图片变化的信号，更新缩略图
    void updateImgThumb(const QImage& curImg, const bool bCurImgChanged,
                                const QString& strFileName);

    //清除缩略图
    void clearImgThumb();

private:
    Ui::DockWidgetThumb *ui;
    //保存完整图片
    QImage m_curImgFull;

    // QWidget interface
protected:
    virtual void resizeEvent(QResizeEvent *evt);
};

#endif // DOCKWIDGETTHUMB_H
