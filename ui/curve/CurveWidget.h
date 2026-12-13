/**
 * @file CurveWidget.h
 * @brief 曲线控件（重做版）：最小骨架与数据源绑定
 *
 * @code
 *   auto *curve = new uikit::CurveWidget(parent);
 *   curve->setPoints(&points);
 * @endcode
 */

#pragma once

#include <QWidget>

#include "Points.h"
#include "types.hpp"

namespace uikit {

class CurveWidget : public QWidget
{
    Q_OBJECT

public:
    using Points = curve::Points<curve::int32, curve::int32>;

    explicit CurveWidget(QWidget *parent = nullptr);
    
    void setPoints(const Points *points);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    const Points *points_{nullptr};
};

}  // namespace uikit
