#include "dockwidgetsetdpi.h"
#include "ui_dockwidgetsetdpi.h"
#include <QMessageBox>
#include <QDebug>

DockWidgetSetDPI::DockWidgetSetDPI(QWidget *parent) :
    QDockWidget(parent),
    ui(new Ui::DockWidgetSetDPI)
{
    ui->setupUi(this);
    //默认比例 -1，表示没有图片的非法状态
    m_dblXDPI_Div_YDPI = -1;
}

DockWidgetSetDPI::~DockWidgetSetDPI()
{
    delete ui;
}

//更新 DPI 信息
void DockWidgetSetDPI::updateImgDPI(const QImage& curImg, const bool bCurImgChanged,
                   const QString& strFileName)
{
    int nXDPM = curImg.dotsPerMeterX(); //X每米的点数
    int nYDPM = curImg.dotsPerMeterY(); //Y每米的点数
    if( (nXDPM < 1) || (nYDPM < 1) )
    {
        //DPM 非法，DPI也非法
        clearDPIInfo();
        return;
    }
    //数据合法，保存比例
    m_dblXDPI_Div_YDPI = double(nXDPM) / double(nYDPM);
    //换算成 DPI
    double dblXDPI = nXDPM * 0.0254;
    double dblYDPI = nYDPM * 0.0254;

    //阻塞信号再修改
    ui->doubleSpinBoxXDPI->blockSignals(true);
    ui->doubleSpinBoxYDPI->blockSignals(true);
    //设置
    ui->doubleSpinBoxXDPI->setValue(dblXDPI);
    ui->doubleSpinBoxYDPI->setValue(dblYDPI);
    //恢复
    ui->doubleSpinBoxXDPI->blockSignals(false);
    ui->doubleSpinBoxYDPI->blockSignals(false);

    //未使用
    Q_UNUSED(bCurImgChanged);
    Q_UNUSED(strFileName);
}

//清空 DPI 信息
void DockWidgetSetDPI::clearDPIInfo()
{
    //默认比例 -1，表示没有图片的非法状态
    m_dblXDPI_Div_YDPI = -1;
    //重置为 0 ，不触发变动信号
    ui->doubleSpinBoxXDPI->blockSignals(true);
    ui->doubleSpinBoxYDPI->blockSignals(true);
    //设置 0
    ui->doubleSpinBoxXDPI->setValue(0);
    ui->doubleSpinBoxYDPI->setValue(0);
    //恢复
    ui->doubleSpinBoxXDPI->blockSignals(false);
    ui->doubleSpinBoxYDPI->blockSignals(false);
}

void DockWidgetSetDPI::on_pushButtonSetImgDPI_clicked()
{
    //判断比例是否非法
    if( m_dblXDPI_Div_YDPI <= 0 )
    {
        return;//非法比例，没有合法图片
    }
    //获取两个 DPI
    double xDPI = ui->doubleSpinBoxXDPI->value();
    double yDPI = ui->doubleSpinBoxYDPI->value();
    // 1 DPM 等于 0.0254 DPI，不能小于这个数
    if( (xDPI < 0.0254) || (yDPI < 0.0254) )
    {
        QMessageBox::warning(this, tr("DPI检查"), tr("DPI数值不能小于0.0254，0.0254代表1米1个点。"));
        return;
    }
    //正常数值，比例蕴含在两个参数里，不需要传是否保持比例
    emit callSetImageDPI(xDPI, yDPI);
}

void DockWidgetSetDPI::on_doubleSpinBoxXDPI_valueChanged(double arg1)
{
    //判断比例是否非法
    if( m_dblXDPI_Div_YDPI <= 0 )
    {
        return;//非法比例，没有合法图片
    }
    //是否保持比例
    bool bKeepXYRatio = ui->checkBoxKeepXYDPIRatio->isChecked();
    if( ! bKeepXYRatio )
    {
        return; //不需要保持比例
    }
    //根据 XDPI，就是 arg1 ，计算 YDPI
    double yDPI = arg1 / m_dblXDPI_Div_YDPI;
    //阻塞信号再设置数值
    ui->doubleSpinBoxYDPI->blockSignals(true);
    ui->doubleSpinBoxYDPI->setValue(yDPI);
    ui->doubleSpinBoxYDPI->blockSignals(false);

}

void DockWidgetSetDPI::on_doubleSpinBoxYDPI_valueChanged(double arg1)
{
    //判断比例是否非法
    if( m_dblXDPI_Div_YDPI <= 0 )
    {
        return;//非法比例，没有合法图片
    }
    //是否保持比例
    bool bKeepXYRatio = ui->checkBoxKeepXYDPIRatio->isChecked();
    if( ! bKeepXYRatio )
    {
        return; //不需要保持比例
    }
    //根据 YDPI，就是 arg1，计算 XDPI
    double xDPI = arg1 * m_dblXDPI_Div_YDPI;
    //阻塞信号再设置数值
    ui->doubleSpinBoxXDPI->blockSignals(true);
    ui->doubleSpinBoxXDPI->setValue(xDPI);
    ui->doubleSpinBoxXDPI->blockSignals(false);
}
