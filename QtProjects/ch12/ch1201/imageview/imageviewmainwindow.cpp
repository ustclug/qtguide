#include "imageviewmainwindow.h"
#include "ui_imageviewmainwindow.h"
#include <QMessageBox>
#include <QDebug>

//默认的图片扩展名字符串，用于文件对话框
const QString ImageViewMainWindow::StrDefaultImageExt = "JPG files(*.jpg *.jpeg *.jp2);;"
                                                                 "PNG files(*.png);;"
                                                                 "BMP files(*.bmp);;"
                                                                 "All files(*)";
//构造函数
ImageViewMainWindow::ImageViewMainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::ImageViewMainWindow)
{
    ui->setupUi(this);
    //创建新的中央部件
    createCentralWidget();
    //设置主窗口标题栏文本
    this->setWindowTitle(tr("Image View 看图软件"));
    //设置窗口初始尺寸
    this->resize(640,480);
    //设置工具栏窗口标题文本
    ui->mainToolBar->setWindowTitle(tr("主工具栏"));
    //关联View菜单即将显示的信号到槽函数
    connect(ui->menu_View, SIGNAL(aboutToShow()),
            this, SLOT(onViewMenuAboutToShow()) );
    //修改标志位默认 false
    m_bCurImgChanged = false;
}

ImageViewMainWindow::~ImageViewMainWindow()
{
    delete ui;
}

//创建自定义的中央部件
void ImageViewMainWindow::createCentralWidget()
{
    //旧的中央部件
    QWidget *oldCentralWid = centralWidget();
    //创建新的滚动区域
    m_pScrollArea = new QScrollArea();
    m_pScrollArea->setObjectName("ScrollArea");
    //创建新的图片显示标签控件
    m_pCentralLabel = new CentralLabel();
    m_pCentralLabel->setObjectName("CentralLabel");
    m_pCentralLabel->resize(0, 0); //初始尺寸0x0
    //自定义标签设置给滚动区域
    m_pScrollArea->setWidget( m_pCentralLabel );
    //设置新的中央部件
    setCentralWidget(m_pScrollArea);
    //删除旧的
    delete oldCentralWid; oldCentralWid = NULL;

    //关联信号和槽函数
    connect(m_pCentralLabel, SIGNAL(sendImgMouseDoubleClickedPos(QPoint,QPoint)),
            this, SLOT(recvImgMouseDoubleClickedPos(QPoint,QPoint)) );
    connect(m_pCentralLabel, SIGNAL(sendImgMouseMovePos(QPoint,QPoint)),
            this, SLOT(recvImgMouseMovePos(QPoint,QPoint)) );
}

//View菜单展开时，设置Windows动作的子菜单
void ImageViewMainWindow::onViewMenuAboutToShow()
{
    //获取现有的子菜单，进行判断
    QMenu *pSubMenu = ui->action_Windows->menu();
    if( NULL == pSubMenu )
    {
        //还没有给 Windows 动作添加子菜单，用主窗口程序默认的右键菜单副本给 Windows 动作
        ui->action_Windows->setMenu( createPopupMenu() );
    }
}

//清除打开文件的状态，清理字符串，图片对象和显示内容
void ImageViewMainWindow::clearOpenState()
{
    //清空文件名
    m_strCurOpenImageName.clear();
    m_imgCurrent = QImage();  //设置为空图对象
    m_imgOrigin = QImage();  //设置为空图对象
    //清除显示
    m_pCentralLabel->clear();
    m_pCentralLabel->resize(0, 0);
    //标志位还原
    m_bCurImgChanged = false;
}

void ImageViewMainWindow::on_action_Open_triggered()
{
    //判断图片是否修改了
    if( m_bCurImgChanged )
    {
        int nRet = QMessageBox::question(this, tr("打开前检查"),
                                         tr("现有图片修改后未保存，是否保存？"),
                                         (QMessageBox::Yes)|(QMessageBox::No),
                                         QMessageBox::Yes );
        if( QMessageBox::Yes == nRet )
        {
            //打开新文件之前，保存旧文件的修改状态
            on_action_Save_triggered();
        }
        //选择 No 就不保存，直接打开新文件
    }

    //先清空旧的
    clearOpenState();
    //获取文件名
    QString strName = QFileDialog::getOpenFileName(this, tr("打开图片"), "", StrDefaultImageExt);
    if( strName.isEmpty() ) //检查文件名
    {
        return;
    }
    //加载图片
    bool bRet = m_imgOrigin.load(strName);
    //判断是否成功
    if( !bRet )
    {
        QMessageBox::warning(this, tr("加载图片"), tr("加载图片错误：%1").arg(strName));
        return;
    }
    //保存文件名
    m_strCurOpenImageName = strName;
    //成功加载，复制原始图到当前图
    m_imgCurrent = m_imgOrigin.copy();
    //当前图和原始图一致
    m_bCurImgChanged = false;

    //显示图片
    m_pCentralLabel->setPixmap( QPixmap::fromImage(m_imgCurrent) );
    //控件与图片尺寸一样大
    m_pCentralLabel->resize( m_imgCurrent.size() );
}

void ImageViewMainWindow::on_action_Save_triggered()
{
    //判断图片是否有内容
    if( m_imgCurrent.isNull() )
    {
        //没有图片
        return;
    }
    if( !m_bCurImgChanged )
    {
        //没变化，返回
        return;
    }
    //有变化
    bool bRet = m_imgCurrent.save(m_strCurOpenImageName);
    if( !bRet )
    {
        //保存失败
        QMessageBox::warning(this, tr("保存文件"),
                             tr("Error，保存到文件失败：%1").arg(m_strCurOpenImageName));
        return;
    }
    else
    {
        //保存成功
        QMessageBox::information(this, tr("保存文件"),
                             tr("OK，保存到文件成功：%1").arg(m_strCurOpenImageName));
        //把新图同步到原始图
        m_imgOrigin = m_imgCurrent.copy();
        //重置修改标志
        m_bCurImgChanged = false;
    }
}

void ImageViewMainWindow::on_actionSave_As_triggered()
{
    //判断图片是否有内容
    if( m_imgCurrent.isNull() )
    {
        //没有图片
        return;
    }
    //获取新的文件名
    QString strNewName = QFileDialog::getSaveFileName(this, tr("另存为文件"), "", StrDefaultImageExt);
    if( strNewName.isEmpty() )
    {
        return;
    }
    //尝试保存文件
    bool bRet = m_imgCurrent.save(strNewName);
    if( !bRet )
    {
        //另存为失败
        QMessageBox::warning(this, tr("另存为文件"),
                             tr("Error，另存为文件失败：%1").arg(strNewName) );
        return;
    }
    else
    {
        //另存为成功
        QMessageBox::information(this, tr("另存为文件"),
                             tr("OK，另存为文件成功：%1").arg(strNewName) );
        return;
    }
}

void ImageViewMainWindow::on_action_Quit_triggered()
{
    //判断图片是否修改了
    if( m_bCurImgChanged )
    {
        int nRet = QMessageBox::question(this, tr("退出程序"),
                                         tr("图片修改后未保存，是否直接退出？"),
                                         (QMessageBox::Yes)|(QMessageBox::No),
                                         QMessageBox::No );
        if( nRet != QMessageBox::Yes )
        {
            return; //不退出
        }
    }
    //退出程序
    qApp->exit();
}

void ImageViewMainWindow::on_action_Half_Size_triggered()
{
    //判断图片是否有内容
    if( m_imgCurrent.isNull() )
    {
        //没有图片
        return;
    }
    //原始尺寸
    QSize oldSize = m_imgCurrent.size();
    QSize newSize = oldSize / 2;  //当前图片长度、宽度都缩小一半
    //执行缩小
    m_imgCurrent = m_imgCurrent.scaled(newSize);
    //更新显示
    m_pCentralLabel->setPixmap( QPixmap::fromImage(m_imgCurrent) );
    m_pCentralLabel->resize( m_imgCurrent.size() );
    //更新修改标志位
    m_bCurImgChanged = true;
}

void ImageViewMainWindow::on_action_Double_Size_triggered()
{
    //判断图片是否有内容
    if( m_imgCurrent.isNull() )
    {
        //没有图片
        return;
    }
    //原始尺寸
    QSize oldSize = m_imgCurrent.size();
    QSize newSize = oldSize * 2;  //当前图片长度、宽度翻倍
    //执行放大
    m_imgCurrent = m_imgCurrent.scaled(newSize);
    //更新显示
    m_pCentralLabel->setPixmap( QPixmap::fromImage(m_imgCurrent) );
    m_pCentralLabel->resize( m_imgCurrent.size() );
    //更新修改标志位
    m_bCurImgChanged = true;
}

void ImageViewMainWindow::on_action_Original_Image_triggered()
{
    //判断图片是否有内容
    if( m_imgOrigin.isNull() )
    {
        //没有图片
        return;
    }
    //判断当前图片是否修改
    if( !m_bCurImgChanged )
    {
        //没有修改，不用还原
        return;
    }
    //复制图片
    m_imgCurrent = m_imgOrigin.copy();
    //更新显示
    m_pCentralLabel->setPixmap( QPixmap::fromImage(m_imgCurrent) );
    m_pCentralLabel->resize( m_imgCurrent.size() );
    //重置标志位为 false
    m_bCurImgChanged = false;
}

void ImageViewMainWindow::on_actionAbout_This_triggered()
{
    QMessageBox::about(this, tr("About Image View"), tr("Image View 看图软件 V1.0"));
}

void ImageViewMainWindow::on_actionAbout_Qt_triggered()
{
    QMessageBox::aboutQt(this, tr("About Qt"));
}

//接收鼠标双击事件的图片内相对坐标和在屏幕的全局坐标
void ImageViewMainWindow::recvImgMouseDoubleClickedPos(const QPoint& ptLocal, const QPoint& ptGlobal)
{
    //判断图片是否有内容
    if( m_imgCurrent.isNull() )
    {
        //没有图片
        return;
    }
    //ptLocal就是图片的像素点位置，获取该点位置颜色值
    QColor pixColor = QColor( m_imgCurrent.pixel(ptLocal) );
    //构建颜色字符串
    QString strPixColor = tr("RGB: %1, %2, %3\r\nHTML: %4").arg(pixColor.red())
            .arg(pixColor.green()).arg(pixColor.blue()).arg( pixColor.name() );
    //设置给剪贴板
    qApp->clipboard()->setText( strPixColor );
    //没有用到全局的坐标
    Q_UNUSED(ptGlobal);
}

//接收鼠标移动事件的图片内相对坐标和在屏幕的全局坐标
void ImageViewMainWindow::recvImgMouseMovePos(const QPoint& ptLocal, const QPoint& ptGlobal)
{
    //判断图片是否有内容
    if( m_imgCurrent.isNull() )
    {
        //没有图片
        return;
    }
    //ptLocal就是图片的像素点位置，获取该点位置颜色值
    QColor pixColor = QColor( m_imgCurrent.pixel(ptLocal) );
    //构建工具提示字符串
    QString strToolTipHTML = tr("<h2>Pos: X %1, Y %2<br>"
                                "RGB: %3, %4, %5<br>"
                                "HTML: %6</h2>")
            .arg(ptLocal.x()).arg(ptLocal.y())
            .arg(pixColor.red()).arg(pixColor.green()).arg(pixColor.blue())
            .arg(pixColor.name());
    //显示
    QToolTip::showText(ptGlobal, strToolTipHTML);
}
