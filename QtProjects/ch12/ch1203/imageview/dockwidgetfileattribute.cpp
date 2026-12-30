#include "dockwidgetfileattribute.h"
#include "ui_dockwidgetfileattribute.h"
#include <QDebug>
#include <QFileInfo>
#include <QDateTime>

DockWidgetFileAttribute::DockWidgetFileAttribute(QWidget *parent) :
    QDockWidget(parent),
    ui(new Ui::DockWidgetFileAttribute)
{
    ui->setupUi(this);
}

DockWidgetFileAttribute::~DockWidgetFileAttribute()
{
    delete ui;
}

//根据主窗口图片变化的信号，更新文件属性信息
void DockWidgetFileAttribute::updateFileAttrInfo(const QImage& curImg,
                            const bool bCurImgChanged,
                            const QString& strFileName)
{
    QString strAllInfo; //逐步拼接形成完整字符串
    //获取不带路径的简短名
    QFileInfo fi(strFileName);
    strAllInfo += tr("文件名：%1 <br>").arg(fi.fileName());
    //文件修改时间
    QDateTime dt = fi.lastModified();
    strAllInfo += tr("修改时间：%1 <br>").arg(dt.toString("yyyy-MM-dd, HH:mm:ss"));
    //文件大小字节
    strAllInfo += tr("文件大小：%1 B<br>").arg(fi.size());
    //是否编辑未保存
    if( bCurImgChanged )
    {
        strAllInfo += tr("编辑：<font color=\"red\">未保存</font><br>");
    }
    else
    {
        strAllInfo += tr("编辑：已保存<br>");
    }
    //图片尺寸
    strAllInfo += tr("当前尺寸：%1 x %2<br>").arg(curImg.width()).arg(curImg.height());
    //颜色深度，1 黑白， 24 真彩色, 32 真彩色（带Alpha）
    strAllInfo += tr("颜色深度：%1 bit<br>").arg(curImg.depth());
    //当前 DPI
    double xDPI = curImg.dotsPerMeterX() * 0.0254;
    double yDPI = curImg.dotsPerMeterY() * 0.0254;
    strAllInfo += tr("水平DPI：%1<br>").arg(xDPI, 0, 'f', 3, '0');
    strAllInfo += tr("垂直DPI：%1<br>").arg(yDPI, 0, 'f', 3, '0');

    //显示
    ui->textBrowserFileAttr->setText(strAllInfo);
}

//清除图片信息
void DockWidgetFileAttribute::clearImgFileInfo()
{
    ui->textBrowserFileAttr->clear();
}
