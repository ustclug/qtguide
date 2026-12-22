#include "centrallabel.h"
#include <QDebug>

CentralLabel::CentralLabel(QWidget *parent) : QLabel(parent)
{
    //开始鼠标移动追踪
    setMouseTracking(true);
}

CentralLabel::~CentralLabel()
{

}

//鼠标双击事件
void CentralLabel::mouseDoubleClickEvent(QMouseEvent *evt)
{
    //控件内的相对坐标
    QPoint ptLocal = evt->pos();
    //转为屏幕全局坐标
    QPoint ptGlobal = mapToGlobal(ptLocal);
    //触发信号
    emit sendImgMouseDoubleClickedPos(ptLocal, ptGlobal);
}
//鼠标移动事件
void CentralLabel::mouseMoveEvent(QMouseEvent *evt)
{
    //控件内的相对坐标
    QPoint ptLocal = evt->pos();
    //转为屏幕全局坐标
    QPoint ptGlobal = mapToGlobal(ptLocal);
    //触发信号
    emit sendImgMouseMovePos(ptLocal, ptGlobal);
}
