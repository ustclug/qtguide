#include "dockwidgetresizeimg.h"
#include "ui_dockwidgetresizeimg.h"
#include <QDebug>
#include <QMessageBox>

DockWidgetResizeImg::DockWidgetResizeImg(QWidget *parent) :
    QDockWidget(parent),
    ui(new Ui::DockWidgetResizeImg)
{
    ui->setupUi(this);
    //默认宽度高度比例
    m_dblWidthDivHeight = -1; //初始值，设置非法值用于后续判断
}

DockWidgetResizeImg::~DockWidgetResizeImg()
{
    delete ui;
}

//更新图片宽度高度信息，记录宽高比例
void DockWidgetResizeImg::updateCurImgSizeInfo(const QImage& curImg, const bool bCurImgChanged,
                          const QString& strFileName)
{
    QSize curSize = curImg.size();
    //记录宽度、高度比例
    m_dblWidthDivHeight = double(curSize.width()) / double(curSize.height());
    //设置宽度和高度
    //阻塞信号后再设置，避免触发数值变动信号
    ui->spinBoxCurWidth->blockSignals(true);
    ui->spinBoxcurHeight->blockSignals(true);
    //设置数值
    ui->spinBoxCurWidth->setValue(curSize.width());
    ui->spinBoxcurHeight->setValue(curSize.height());
    //解除阻塞
    ui->spinBoxCurWidth->blockSignals(false);
    ui->spinBoxcurHeight->blockSignals(false);
    //未使用
    Q_UNUSED(bCurImgChanged);
    Q_UNUSED(strFileName);
}

//清空信息
void DockWidgetResizeImg::clearSizeInfo()
{
    //默认宽度高度比例
    m_dblWidthDivHeight = -1; //初始值，设置非法值用于后续判断

    //阻塞信号后再设置，避免触发数值变动信号
    ui->spinBoxCurWidth->blockSignals(true);
    ui->spinBoxcurHeight->blockSignals(true);
    //设置数值
    ui->spinBoxCurWidth->setValue(0);
    ui->spinBoxcurHeight->setValue(0);
    //解除阻塞
    ui->spinBoxCurWidth->blockSignals(false);
    ui->spinBoxcurHeight->blockSignals(false);
}

//设置图片新尺寸
void DockWidgetResizeImg::on_pushButtonSetImgSize_clicked()
{
    //判断宽度高度比例是否非法
    if( m_dblWidthDivHeight <= 0 )
    {
        return; //没有宽度高度比例，没有图片
    }
    //是否保持宽高比例
    bool bKeepAspectRatio = ui->checkBoxKeepAspectRatio->isChecked();
    //新尺寸
    QSize szNew;
    szNew.setWidth( ui->spinBoxCurWidth->value() );
    szNew.setHeight( ui->spinBoxcurHeight->value() );
    //判断尺寸是否为空，宽度、高度有一个为 0或负数 就是空的
    if( szNew.isEmpty() )
    {
        QMessageBox::warning(this, tr("尺寸检查"), tr("新尺寸为空，宽度和高度不能为 0 ！"));
        return;
    }
    //有正常尺寸，触发修改图片尺寸的信号
    if(bKeepAspectRatio)
    {
        emit callResizeCurImg(szNew, Qt::KeepAspectRatio);
    }
    else
    {
        emit callResizeCurImg(szNew, Qt::IgnoreAspectRatio);
    }
}

//根据宽度变化，同步设置高度
void DockWidgetResizeImg::on_spinBoxCurWidth_valueChanged(int arg1)
{
    //判断宽度高度比例是否非法
    if( m_dblWidthDivHeight <= 0 )
    {
        return; //没有宽度高度比例，没有图片
    }

    //是否保持宽高比例
    bool bKeepAspectRatio = ui->checkBoxKeepAspectRatio->isChecked();
    if( ! bKeepAspectRatio )
    {
        return;  //忽略宽度高度比例，不用同步设置
    }
    //计算高度
    int nNewHeight = qRound( arg1 / m_dblWidthDivHeight );
    //根据宽度同步设置高度，避免触发变动信号
    ui->spinBoxcurHeight->blockSignals(true);
    ui->spinBoxcurHeight->setValue(nNewHeight);
    ui->spinBoxcurHeight->blockSignals(false);
}

//根据高度变化，同步设置宽度
void DockWidgetResizeImg::on_spinBoxcurHeight_valueChanged(int arg1)
{
    //判断宽度高度比例是否非法
    if( m_dblWidthDivHeight <= 0 )
    {
        return; //没有宽度高度比例，没有图片
    }

    //是否保持宽高比例
    bool bKeepAspectRatio = ui->checkBoxKeepAspectRatio->isChecked();
    if( ! bKeepAspectRatio )
    {
        return;  //忽略宽度高度比例，不用同步设置
    }
    //计算宽度
    int nNewWidth = qRound( arg1 * m_dblWidthDivHeight );
    //根据高度同步设置宽度，避免触发变动信号
    ui->spinBoxCurWidth->blockSignals(true);
    ui->spinBoxCurWidth->setValue(nNewWidth);
    ui->spinBoxCurWidth->blockSignals(false);
}
