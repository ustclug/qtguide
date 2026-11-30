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

};

#endif // IMAGEVIEWMAINWINDOW_H
