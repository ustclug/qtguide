#ifndef CENTRALLABEL_H
#define CENTRALLABEL_H

#include <QWidget>
#include <QLabel>
#include <QMouseEvent>
#include <QPoint>

class CentralLabel : public QLabel
{
    Q_OBJECT
public:
    explicit CentralLabel(QWidget *parent = 0);
    ~CentralLabel();

signals:
    //鼠标双击事件的信号，发送鼠标位置在控件内的相对坐标，和在屏幕的全局坐标
    void sendImgMouseDoubleClickedPos(const QPoint& ptLocal, const QPoint& ptGlobal);
    //鼠标移动事件的信号，发送鼠标位置在控件内的相对坐标，和在屏幕的全局坐标
    void sendImgMouseMovePos(const QPoint& ptLocal, const QPoint& ptGlobal);

public slots:

    // QWidget interface
protected:
    virtual void mouseDoubleClickEvent(QMouseEvent *evt); //带参数 evt
    virtual void mouseMoveEvent(QMouseEvent *evt); //带参数 evt
};

#endif // CENTRALLABEL_H
