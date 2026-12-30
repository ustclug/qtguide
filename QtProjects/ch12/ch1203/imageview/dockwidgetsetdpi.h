#ifndef DOCKWIDGETSETDPI_H
#define DOCKWIDGETSETDPI_H

#include <QDockWidget>

namespace Ui {
class DockWidgetSetDPI;
}

class DockWidgetSetDPI : public QDockWidget
{
    Q_OBJECT

public:
    explicit DockWidgetSetDPI(QWidget *parent = 0);
    ~DockWidgetSetDPI();

signals:
    //设置图片DPI
    void callSetImageDPI(double xDPI, double yDPI);

public slots:
    //更新 DPI 信息
    void updateImgDPI(const QImage& curImg, const bool bCurImgChanged,
                       const QString& strFileName);
    //清空 DPI 信息
    void clearDPIInfo();

private slots:
    void on_pushButtonSetImgDPI_clicked();

    void on_doubleSpinBoxXDPI_valueChanged(double arg1);

    void on_doubleSpinBoxYDPI_valueChanged(double arg1);

private:
    Ui::DockWidgetSetDPI *ui;
    //X、Y的DPI比例
    double m_dblXDPI_Div_YDPI;
};

#endif // DOCKWIDGETSETDPI_H
