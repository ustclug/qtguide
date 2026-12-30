#ifndef DOCKWIDGETRESIZEIMG_H
#define DOCKWIDGETRESIZEIMG_H

#include <QDockWidget>
#include <QSize>

namespace Ui {
class DockWidgetResizeImg;
}

class DockWidgetResizeImg : public QDockWidget
{
    Q_OBJECT

public:
    explicit DockWidgetResizeImg(QWidget *parent = 0);
    ~DockWidgetResizeImg();

signals:
    //通知主窗口修改图片尺寸
    void callResizeCurImg(QSize szNew, Qt::AspectRatioMode aspectRatioMode);

public slots:
    //更新图片宽度高度信息，记录宽高比例
    void updateCurImgSizeInfo(const QImage& curImg, const bool bCurImgChanged,
                              const QString& strFileName);
    //清空信息
    void clearSizeInfo();

private slots:
    void on_pushButtonSetImgSize_clicked();

    void on_spinBoxCurWidth_valueChanged(int arg1);

    void on_spinBoxcurHeight_valueChanged(int arg1);

private:
    Ui::DockWidgetResizeImg *ui;
    //记录宽度、高度比例
    double m_dblWidthDivHeight;
};

#endif // DOCKWIDGETRESIZEIMG_H
