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
    //设置窗口较大的初始尺寸，方便创建停靠窗口
    this->resize(1000, 720);
    //设置工具栏窗口标题文本
    ui->mainToolBar->setWindowTitle(tr("主工具栏"));
    //关联View菜单即将显示的信号到槽函数
    connect(ui->menu_View, SIGNAL(aboutToShow()),
            this, SLOT(onViewMenuAboutToShow()) );
    //修改标志位默认 false
    m_bCurImgChanged = false;

    //工具栏、状态栏初始化函数
    initToolBar();
    initStatusBar();

    //创建停靠窗口
    createDockWidgets();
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

//初始化工具栏
void ImageViewMainWindow::initToolBar()
{
    //自定义部件对象所需列表
    QStringList listColorTextFormat;
    listColorTextFormat<<"Hide color text tooltip"
                       <<"H1 format color text tooltip"
                       <<"H2 format color text tooltip"
                       <<"H3 format color text tooltip"
                       <<"Plain format color text tooltip";
    //默认序号
    m_nColorTextFormat = 2;
    //创建组合框动作对象
    m_pActColorTextFormat = new ComboBoxAction(listColorTextFormat, m_nColorTextFormat);
    //添加第一次，给 View 菜单
    ui->menu_View->addAction(m_pActColorTextFormat);
    //添加第二次，给工具栏
    ui->mainToolBar->addAction(m_pActColorTextFormat);

    //关联组合框序号变动信号到槽函数
    connect(m_pActColorTextFormat, SIGNAL(triggered(int)),
            this, SLOT(onComboBoxActTriggered(int)) );
}

//初始化状态栏
void ImageViewMainWindow::initStatusBar()
{
    //创建3个标签
    m_pLabelNormalFilePath = new QLabel();
    m_pLabelPermanentCurSize = new QLabel("CurSize: ");
    m_pLabelPermanentSaveState = new QLabel("SaveState");
    //永久控件设置一下最小宽度
    m_pLabelPermanentCurSize->setMinimumWidth(160);
    m_pLabelPermanentSaveState->setMinimumWidth(80);
    //添加到状态栏
    //1个正常信息控件
    ui->statusBar->addWidget(m_pLabelNormalFilePath);
    //2个永久信息控件
    ui->statusBar->addPermanentWidget(m_pLabelPermanentCurSize);
    ui->statusBar->addPermanentWidget(m_pLabelPermanentSaveState);

    //关联信号到槽函数
    connect(this, SIGNAL(curImgChanged(QImage,bool,QString)),
            this, SLOT(updateStatusCurImgInfo(QImage,bool,QString)) );
}

//创建停靠窗口
void ImageViewMainWindow::createDockWidgets()
{
    //文件属性窗口
    m_pDWFileAttribute = new DockWidgetFileAttribute();
    m_pDWFileAttribute->widget()->setMinimumSize(160,160);
    //初始停靠左边
    addDockWidget(Qt::LeftDockWidgetArea, m_pDWFileAttribute);
    //关联信号到槽函数
    connect(this, SIGNAL(curImgChanged(QImage,bool,QString)),
            m_pDWFileAttribute, SLOT(updateFileAttrInfo(QImage,bool,QString)) );
    connect(this, SIGNAL(curImgCleared()),
            m_pDWFileAttribute, SLOT(clearImgFileInfo()) );

    //缩略图窗口
    m_pDWThumb = new DockWidgetThumb();
    m_pDWThumb->widget()->setMinimumSize(160,160);
    //初始停靠左边
    addDockWidget(Qt::LeftDockWidgetArea, m_pDWThumb);
    //关联信号和槽函数
    connect(this, SIGNAL(curImgChanged(QImage,bool,QString)),
            m_pDWThumb, SLOT(updateImgThumb(QImage,bool,QString)) );
    connect(this, SIGNAL(curImgCleared()),
            m_pDWThumb, SLOT(clearImgThumb()) );

    //缩放图片尺寸窗口
    m_pDWResizeImg = new DockWidgetResizeImg();
    m_pDWResizeImg->widget()->setMinimumSize(160,160);
    //初始停靠右边
    addDockWidget(Qt::RightDockWidgetArea, m_pDWResizeImg);
    //关联信号和槽函数
    connect(this, SIGNAL(curImgChanged(QImage,bool,QString)),
            m_pDWResizeImg, SLOT(updateCurImgSizeInfo(QImage,bool,QString)) );
    connect(this, SIGNAL(curImgCleared()),
            m_pDWResizeImg, SLOT(clearSizeInfo()) );
    connect(m_pDWResizeImg, SIGNAL(callResizeCurImg(QSize,Qt::AspectRatioMode)),
            this, SLOT(resizeCurImg(QSize,Qt::AspectRatioMode)) );

    //设置 DPI 窗口
    m_pDWSetDPI = new DockWidgetSetDPI();
    m_pDWSetDPI->widget()->setMinimumSize(160,160);
    //初始停靠右边
    addDockWidget(Qt::RightDockWidgetArea, m_pDWSetDPI);
    //关联信号和槽函数
    connect(this, SIGNAL(curImgChanged(QImage,bool,QString)),
            m_pDWSetDPI, SLOT(updateImgDPI(QImage,bool,QString)) );
    connect(this, SIGNAL(curImgCleared()),
            m_pDWSetDPI, SLOT(clearDPIInfo()) );
    connect(m_pDWSetDPI, SIGNAL(callSetImageDPI(double,double)),
            this, SLOT(setImgDPI(double,double)) );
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

    //补充，状态栏恢复到未打开文件的状态
    m_pLabelNormalFilePath->clear();
    m_pLabelPermanentCurSize->setText("CurSize: ");
    m_pLabelPermanentSaveState->setText("SaveState");

    //清理状态，同步各个停靠窗口
    emit curImgCleared();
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

    //触发信号，图片变化
    emit curImgChanged(m_imgCurrent, m_bCurImgChanged, m_strCurOpenImageName);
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

        //保存后文件写入状态变化，触发信号更新状态栏
        emit curImgChanged(m_imgCurrent, m_bCurImgChanged, m_strCurOpenImageName);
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
    //触发信号，图片变化
    emit curImgChanged(m_imgCurrent, m_bCurImgChanged, m_strCurOpenImageName);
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
    //触发信号，图片变化
    emit curImgChanged(m_imgCurrent, m_bCurImgChanged, m_strCurOpenImageName);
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
    //触发信号，图片变化
    emit curImgChanged(m_imgCurrent, m_bCurImgChanged, m_strCurOpenImageName);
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
    //工具提示的格式序号小于1 ， -1 序号和 0 序号都不显示工具提示
    if( m_nColorTextFormat < 1 )
    {
        return;
    }

    //ptLocal就是图片的像素点位置，获取该点位置颜色值
    QColor pixColor = QColor( m_imgCurrent.pixel(ptLocal) );
    //构建工具提示字符串，基本信息
    QString strToolTipHTMLBase = tr("Pos: X %1, Y %2<br>"
                                "RGB: %3, %4, %5<br>"
                                "HTML: %6")
            .arg(ptLocal.x()).arg(ptLocal.y())
            .arg(pixColor.red()).arg(pixColor.green()).arg(pixColor.blue())
            .arg(pixColor.name());
    //完整 html 字符串
    QString strToolTipHTML;
    //判断格式的序号
    switch (m_nColorTextFormat) {
    case 1:
        strToolTipHTML = tr("<h1>%1</h1>").arg(strToolTipHTMLBase);
        break;
    case 2:
        strToolTipHTML = tr("<h2>%1</h2>").arg(strToolTipHTMLBase);
        break;
    case 3:
        strToolTipHTML = tr("<h3>%1</h3>").arg(strToolTipHTMLBase);
        break;
    default:
        strToolTipHTML = strToolTipHTMLBase;
        break;
    }
    //显示
    QToolTip::showText(ptGlobal, strToolTipHTML);
}

//组合框动作对象序号变动的槽函数
void ImageViewMainWindow::onComboBoxActTriggered(int curIndex)
{
    if( curIndex < 0 ) //序号不合法
    {
        return;
    }
    //合法序号，保存序号到成员
    m_nColorTextFormat = curIndex;

    //判断序号是否为 0， 0 是不显示工具提示
    if( 0 == curIndex  )
    {
        //直接关闭中央部件的鼠标追踪，节省CPU资源
        m_pCentralLabel->setMouseTracking(false);
        return;
    }
    //大于 0 的合法序号
    //设置开启鼠标追踪
    m_pCentralLabel->setMouseTracking(true);
    //后续由 recvImgMouseMovePos() 函数判断如何显示
    return;
}

//更新图片的状态栏信息
void ImageViewMainWindow::updateStatusCurImgInfo(const QImage& curImg,
                        const bool bCurImgChanged, const QString & strFileName)
{
    //文件名设置给正常信息控件
    m_pLabelNormalFilePath->setText( strFileName );

    //当前图片尺寸
    QSize szImg = curImg.size();
    QString strSize = tr("CurSize: %1 x %2").arg(szImg.width()).arg(szImg.height());
    m_pLabelPermanentCurSize->setText(strSize);

    //修改后未保存状态
    if(bCurImgChanged)
    {
        m_pLabelPermanentSaveState->setText(tr("<font color=\"red\">Unsaved</font>"));
    }
    else
    {
        m_pLabelPermanentSaveState->setText(tr("Saved"));
    }
}

//关闭之前检查文件是否修改，类似 Quit 菜单项
void ImageViewMainWindow::closeEvent(QCloseEvent *evt)
{
    qDebug()<<"closeEvent: check img save state.";
    //判断图片是否修改了
    if( m_bCurImgChanged )
    {
        int nRet = QMessageBox::question(this, tr("退出程序"),
                                         tr("图片修改后未保存，是否直接退出？"),
                                         (QMessageBox::Yes)|(QMessageBox::No),
                                         QMessageBox::No );
        if( nRet != QMessageBox::Yes )
        {
            //忽略关闭事件，不退出
            evt->ignore();
            return; //不退出
        }
    }
    //需要退出，就接受事件
    evt->accept();
    return;
}

//设置图片尺寸
void ImageViewMainWindow::resizeCurImg(QSize szNew, Qt::AspectRatioMode aspectRatioMode)
{
    if(m_imgCurrent.isNull())
    {
        return; //没有图片
    }
    if( m_imgCurrent.size() == szNew )
    {
        qDebug()<<"resizeCurImg():  Same size.";
        return;
    }
    //重新设置图片大小
    m_imgCurrent = m_imgCurrent.scaled(szNew, aspectRatioMode);
    //更新显示
    m_pCentralLabel->setPixmap( QPixmap::fromImage(m_imgCurrent) );
    m_pCentralLabel->resize( m_imgCurrent.size() );
    //更新修改标志位
    m_bCurImgChanged = true;
    //触发变化信号
    emit curImgChanged(m_imgCurrent, m_bCurImgChanged, m_strCurOpenImageName);
}

//设置图片DPI
void ImageViewMainWindow::setImgDPI(double xDPI, double yDPI)
{
    if(m_imgCurrent.isNull())
    {
        return; //没有图片
    }
    //现有 DPM
    const int nOldXDPM = m_imgCurrent.dotsPerMeterX();
    const int nOldYDPM = m_imgCurrent.dotsPerMeterY();
    //计算新的 DPM
    int nNewXDPM = qRound(xDPI / 0.0254);
    int nNewYDPM = qRound(yDPI / 0.0254);
    //如果都一致，就不用设置
    if( (nOldXDPM == nNewXDPM) && (nOldYDPM == nNewYDPM) )
    {
        qDebug()<<"setImgDPI(): DPM/DPI still same.";
        return;
    }
    //设置 DPM
    m_imgCurrent.setDotsPerMeterX(nNewXDPM);
    m_imgCurrent.setDotsPerMeterY(nNewYDPM);
    //变动更新显示
    m_pCentralLabel->setPixmap( QPixmap::fromImage(m_imgCurrent) );
    m_pCentralLabel->resize( m_imgCurrent.size() );
    //更新修改标志位
    m_bCurImgChanged = true;
    //触发变化信号
    emit curImgChanged(m_imgCurrent, m_bCurImgChanged, m_strCurOpenImageName);
}
