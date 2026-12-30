#include "dockwidgetthumb.h"
#include "ui_dockwidgetthumb.h"

DockWidgetThumb::DockWidgetThumb(QWidget *parent) :
    QDockWidget(parent),
    ui(new Ui::DockWidgetThumb)
{
    ui->setupUi(this);
    //清空标签
    ui->labelThumb->clear();
    //设置背景色为灰色
    ui->labelThumb->setStyleSheet("background-color: rgb(160, 160, 160);");
    //内容居中
    ui->labelThumb->setAlignment(Qt::AlignCenter);
    //标签用于显示动态变化的图片时，要设置好最小尺寸，方便窗口分配各个控件尺寸
    ui->labelThumb->setMinimumSize(100, 100);
}

DockWidgetThumb::~DockWidgetThumb()
{
    delete ui;
}

//根据主窗口图片变化的信号，更新缩略图
void DockWidgetThumb::updateImgThumb(const QImage& curImg, const bool bCurImgChanged,
                            const QString& strFileName)
{
    //保存完整图片
    m_curImgFull = curImg;
    //标签控件的尺寸
    QSize szLabel = ui->labelThumb->size();
    //保持宽度高度比
    QImage imgThumb = m_curImgFull.scaled(szLabel, Qt::KeepAspectRatio);
    //设置给标签
    ui->labelThumb->setPixmap( QPixmap::fromImage(imgThumb) );
    //未使用
    Q_UNUSED(bCurImgChanged);
    Q_UNUSED(strFileName);
}

//清除缩略图
void DockWidgetThumb::clearImgThumb()
{
    //清空图片对象
    m_curImgFull = QImage();
    //清空标签
    ui->labelThumb->clear();
}

//根据窗口尺寸变化，调整缩略图大小
void DockWidgetThumb::resizeEvent(QResizeEvent *evt)
{
    if( m_curImgFull.isNull() )
    {
        evt->accept();
        return; //没有图片内容
    }
    //有图片内容，根据当前尺寸缩放缩略图
    //标签控件的尺寸
    QSize szLabel = evt->size();
    //保持宽度高度比
    QImage imgThumb = m_curImgFull.scaled(szLabel, Qt::KeepAspectRatio);
    //设置给标签
    ui->labelThumb->setPixmap( QPixmap::fromImage(imgThumb) );
    //接受事件
    evt->accept();
}
