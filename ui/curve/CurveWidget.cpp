/**
 * @file CurveWidget.cpp
 * @brief 曲线控件骨架实现：当前只画背景色，渲染逻辑待逐步加入
 */

#include "CurveWidget.h"

#include <QPainter>
#include <QPaintEvent>

namespace uikit {

CurveWidget::CurveWidget(QWidget *parent)
    : QWidget(parent)
{
}

void CurveWidget::paintEvent(QPaintEvent *event)
{

}

void CurveWidget::setPoints(const Points *points)
{
    points_ = points;
}



}  // namespace uikit
