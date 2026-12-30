#ifndef IMAGEVIEWMAINWINDOW_H
#define IMAGEVIEWMAINWINDOW_H

#include <QMainWindow>
#include <QScrollArea> //作为中央部件
#include "centrallabel.h" //用 QScrollArea 包裹自定义标签控件，显示大图
#include <QImage>  //面向图片的读写
#include <QPixmap> //面向屏幕绘图
#include <QToolTip> //工具提示类，显示图片像素点的颜色值
#include <QClipboard>  //双击图片像素点时，向剪贴板复制该点的颜色值文本
#include <QFileDialog> //选择文件
#include <QColor>  // 颜色对象
#include "comboboxaction.h"  //自定义部件动作类
#include <QLabel>
#include <QCloseEvent>
//停靠窗口类
#include "dockwidgetfileattribute.h" //文件属性
#include "dockwidgetthumb.h" //缩略图
#include "dockwidgetresizeimg.h" //缩放图片尺寸
#include "dockwidgetsetdpi.h" //设置 DPI

namespace Ui {
class ImageViewMainWindow;
}

class ImageViewMainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit ImageViewMainWindow(QWidget *parent = 0);
    ~ImageViewMainWindow();

    //声明图片扩展名字符串
    const static QString StrDefaultImageExt;

signals:
    //当前图片状态变化，图片编辑、状态变化、读写图片文件都触发该信号，用于更新状态栏
    void curImgChanged(const QImage& curImg, const bool bCurImgChanged,
                       const QString& strFileName);
    //清理工作，关闭文件时触发
    void curImgCleared();

private slots:
    void on_action_Open_triggered();

    void on_action_Save_triggered();

    void on_actionSave_As_triggered();

    void on_action_Quit_triggered();

    void on_action_Half_Size_triggered();

    void on_action_Double_Size_triggered();

    void on_action_Original_Image_triggered();

    void on_actionAbout_This_triggered();

    void on_actionAbout_Qt_triggered();

    //接收鼠标双击事件的图片内相对坐标和在屏幕的全局坐标
    void recvImgMouseDoubleClickedPos(const QPoint& ptLocal, const QPoint& ptGlobal);
    //接收鼠标移动事件的图片内相对坐标和在屏幕的全局坐标
    void recvImgMouseMovePos(const QPoint& ptLocal, const QPoint& ptGlobal);

    //View菜单展开时，设置Windows动作的子菜单
    void onViewMenuAboutToShow();

    //组合框动作对象序号变动的槽函数
    void onComboBoxActTriggered(int curIndex);

    //更新图片的状态栏信息
    void updateStatusCurImgInfo(const QImage& curImg, const bool bCurImgChanged,
                                const QString& strFileName);

    //设置图片尺寸
    void resizeCurImg(QSize szNew, Qt::AspectRatioMode aspectRatioMode);

    //设置图片DPI
    void setImgDPI(double xDPI, double yDPI);


private:
    Ui::ImageViewMainWindow *ui;
    //滚动区域对象
    QScrollArea *m_pScrollArea;
    //图片显示的标签控件
    CentralLabel *m_pCentralLabel;
    //创建自定义的中央部件
    void createCentralWidget();

    //打开的图片文件名
    QString m_strCurOpenImageName;
    //打开后的原始图片对象
    QImage m_imgOrigin;
    //用于保存尺寸变化后的当前图片
    QImage m_imgCurrent;
    //保存图片是否有修改的变化，缩放尺寸等
    bool m_bCurImgChanged;

    //清除打开文件的状态，清理字符串，图片对象和显示内容
    void clearOpenState();

    //自定义部件动作对象指针
    ComboBoxAction *m_pActColorTextFormat;
    //保存组合框的序号值，对应显示颜色文本工具提示的格式
    int m_nColorTextFormat;
    //初始化工具栏
    void initToolBar();

    //状态栏，1个正常信息控件，2个永久信息控件
    QLabel *m_pLabelNormalFilePath; //文件名
    QLabel *m_pLabelPermanentCurSize; //图片尺寸
    QLabel *m_pLabelPermanentSaveState; //是否保存了
    //初始化状态栏
    void initStatusBar();

    //添加四个停靠窗口
    DockWidgetFileAttribute *m_pDWFileAttribute;//文件属性
    DockWidgetThumb *m_pDWThumb; //缩略图
    DockWidgetResizeImg *m_pDWResizeImg; //缩放图片尺寸
    DockWidgetSetDPI *m_pDWSetDPI; //设置DPI
    //创建停靠窗口
    void createDockWidgets();


    // QWidget interface
protected:
    virtual void closeEvent(QCloseEvent *evt);

};

#endif // IMAGEVIEWMAINWINDOW_H
