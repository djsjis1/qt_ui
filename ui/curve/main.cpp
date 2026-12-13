/**
 * @file main.cpp
 * @brief curve 控件演示入口：定时器按 1 kHz 造数写入 Points，控件请求重绘
 *
 * 当前 CurveWidget::paintEvent 还是空实现，窗口只显示背景色；
 * 本 demo 用于验证「数据层写入 → 控件绑定 → 定时刷新」这条链路。
 * 绘制实现后无需改动本文件。
 */

#include <QApplication>
#include <QTimer>

#include <cmath>
#include <memory>
#include <vector>

#include "CurveWidget.h"

namespace {

constexpr int kTimerIntervalMs = 10; ///< 每 10 ms 投递一批
constexpr int kSamplesPerTick = 10;  ///< 每批 10 点，合计 1 kHz

}  // namespace

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // Points 固定容量约 8MB，必须堆分配（默认栈 1MB 会溢出）
    auto storage = std::make_unique<curve::Points<curve::int32, curve::int32>>();
    auto *points = storage.get();

    uikit::CurveWidget widget;
    widget.setPoints(points);
    widget.setWindowTitle(QStringLiteral("curve 控件演示"));
    widget.resize(1000, 600);
    widget.show();

    QTimer sampleTimer;
    sampleTimer.setTimerType(Qt::PreciseTimer);
    curve::int32 nextX = 0;
    QObject::connect(&sampleTimer, &QTimer::timeout, &widget, [points, &widget, &nextX]() {
        std::vector<curve::Point<curve::int32, curve::int32>> batch;
        batch.reserve(kSamplesPerTick);
        for (int i = 0; i < kSamplesPerTick; ++i)
        {
            const double value = std::sin(double(nextX) * 0.01) * 1000.0;
            batch.push_back({nextX, static_cast<curve::int32>(value)});
            ++nextX;
        }
        points->addPoints(batch);
        widget.update();  // 数据变了请求重绘
    });
    sampleTimer.start(kTimerIntervalMs);

    return app.exec();
}
