

#include "types.hpp"
#include <vector>
#include <atomic>
#include <limits>
#include <algorithm>
#include <cstddef>

#ifndef POINTS_H
#define POINTS_H
// 固定容量环形点缓冲：写满后整块淘汰最旧点，head_ 始终对齐块边界

namespace curve
{
    template <typename X = double, typename Y = X>
    class Points
    {
    public:
        using Point = curve::Point<X, Y>;
        static constexpr std::size_t kMaxPoints = 4096 * 256; // 最大点数
        static constexpr std::size_t kBlockSize = 4096;       // 块大小：极值按物理块缓存
        std::atomic<std::uint64_t> version_{0};               // 版本号  用于给外部判断是否进行数据更新

        Points()
        {
            init();
        }

        // 添加点
        void addPoint(const Point &point)
        {
            appendOne(point);
            version_.fetch_add(1, std::memory_order_release);
        }

        // 添加点数组：逐点走 appendOne，版本号整批只通知一次
        void addPoints(const std::vector<Point> &points)
        {
            for (const auto &pt : points)
            {
                appendOne(pt);
            }
            if (!points.empty()) // 空批量不误报版本变化，避免视图层白重绘
            {
                version_.fetch_add(1, std::memory_order_release);
            }
        }

        // 清空点：只重置游标，不能 points_.clear()（环形写入要求 size 恒等于容量）
        void clearPoints()
        {
            head_ = 0;
            count_ = 0;
            resetBounds();
            for (BlockBounds<X, Y> &blk : blocks_) // 块缓存同步清空
            {
                blk = BlockBounds<X, Y>{};
            }
            version_.fetch_add(1, std::memory_order_release);
        }

        // 获取点数组：按 x 范围查询
        void getPoints(X rangeStart, X rangeEnd, std::vector<Point> &out) const
        {
            out.clear();
            if (count_ == 0 || rangeStart > rangeEnd)
            {
                return;
            }

            // 二分找左边界：第一个 x >= rangeStart 的逻辑下标
            std::size_t low = 0;
            std::size_t high = count_;
            while (low < high)
            {
                const std::size_t mid = low + (high - low) / 2;
                if (points_[(head_ + mid) % kMaxPoints].x < rangeStart)
                {
                    low = mid + 1;
                }
                else
                {
                    high = mid;
                }
            }

            // 从左边界顺序扫，x 单调保证超出 rangeEnd 后可直接停止
            for (std::size_t i = low; i < count_; ++i)
            {
                const Point &pt = points_[(head_ + i) % kMaxPoints];
                if (pt.x > rangeEnd)
                {
                    break;
                }
                out.push_back(pt);
            }
        }

        // 当前点数
        std::size_t size() const noexcept
        {
            return count_;
        }

        // 按逻辑下标读点：0 = 最旧，size()-1 = 最新；调用方保证 i < size()
        const Point &at(std::size_t i) const noexcept
        {
            return points_[(head_ + i) % kMaxPoints];
        }

        // 取 x 范围内点的极值（含两端）：整块在范围内直接用块聚合，只对部分相交的边界块逐点扫；
        // 返回值的 minX > maxX 表示该段无点
        BlockBounds<X, Y> getBounds(X rangeStart, X rangeEnd) const
        {
            BlockBounds<X, Y> out;
            if (count_ == 0 || rangeStart > rangeEnd)
            {
                return out;
            }

            bool found = false;
            const std::size_t blockCount = (count_ + kBlockSize - 1) / kBlockSize;
            for (std::size_t j = 0; j < blockCount; ++j)
            {
                const std::size_t begin = (head_ + j * kBlockSize) % kMaxPoints; // 块首物理槽，块不跨回绕点
                const std::size_t n = std::min(kBlockSize, count_ - j * kBlockSize);
                const BlockBounds<X, Y> &blk = blocks_[begin / kBlockSize];

                if (blk.maxX < rangeStart || blk.minX > rangeEnd)
                {
                    continue; // 整块在范围外
                }

                if (blk.minX >= rangeStart && blk.maxX <= rangeEnd) // 整块在范围内：用缓存聚合
                {
                    if (found)
                    {
                        out.minY = std::min(out.minY, blk.minY);
                        out.maxY = std::max(out.maxY, blk.maxY);
                    }
                    else
                    {
                        out.minX = blk.minX;
                        out.minY = blk.minY;
                        out.maxY = blk.maxY;
                        found = true;
                    }
                    out.maxX = blk.maxX;
                    continue;
                }

                for (std::size_t i = 0; i < n; ++i) // 部分相交的边界块：逐点扫
                {
                    const Point &pt = points_[begin + i];
                    if (pt.x < rangeStart || pt.x > rangeEnd)
                    {
                        continue;
                    }
                    if (found)
                    {
                        out.maxX = pt.x;
                        out.minY = std::min(out.minY, pt.y);
                        out.maxY = std::max(out.maxY, pt.y);
                    }
                    else
                    {
                        out.minX = out.maxX = pt.x;
                        out.minY = out.maxY = pt.y;
                        found = true;
                    }
                }
            }
            return out;
        }


        
    private:
        std::vector<Point> points_;            // 环形数组：size 恒等于 kMaxPoints
        std::vector<BlockBounds<X, Y>> blocks_; // 块缓存：块 b 覆盖下标 [b*kBlockSize, (b+1)*kBlockSize)，size 恒等于 kMaxPoints/kBlockSize
        std::size_t head_{0};                  // 头部索引（最旧点的物理位置）
        std::size_t count_{0};                 // 当前点数，不超过 kMaxPoints

        X minX_ = std::numeric_limits<X>::max();
        X maxX_ = std::numeric_limits<X>::lowest();
        Y minY_ = std::numeric_limits<Y>::max();
        Y maxY_ = std::numeric_limits<Y>::lowest();


        void appendOne(const Point &point) noexcept
        {
            if (count_ == kMaxPoints) // 已满：整块淘汰最旧块，head_ 始终保持块对齐
            {
                head_ = (head_ + kBlockSize) % kMaxPoints;
                count_ -= kBlockSize;

                // 极值点可能刚被淘汰，按剩余块的聚合重算全局极值（每 kBlockSize 个点一次，摊销可忽略）
                resetBounds();
                const std::size_t blockCount = (count_ + kBlockSize - 1) / kBlockSize;
                for (std::size_t j = 0; j < blockCount; ++j)
                {
                    const std::size_t begin = (head_ + j * kBlockSize) % kMaxPoints;
                    const BlockBounds<X, Y> &blk = blocks_[begin / kBlockSize];
                    minX_ = std::min(minX_, blk.minX);
                    maxX_ = std::max(maxX_, blk.maxX);
                    minY_ = std::min(minY_, blk.minY);
                    maxY_ = std::max(maxY_, blk.maxY);
                }
            }

            const std::size_t writePos = (head_ + count_) % kMaxPoints;
            points_[writePos] = point; // 写到逻辑尾部（取模！）
            ++count_;

            BlockBounds<X, Y> &blk = blocks_[writePos / kBlockSize];
            if (writePos % kBlockSize == 0) // 块首点：聚合从这点起算
            {
                blk.minX = point.x;
                blk.minY = blk.maxY = point.y;
            }
            else
            {
                blk.minY = std::min(blk.minY, point.y);
                blk.maxY = std::max(blk.maxY, point.y);
            }
            blk.maxX = point.x;

            updateBounds(point);
        }

        void init()
        {
            points_.resize(kMaxPoints); // 关键：size 必须等于容量，reserve 只给 capacity
            blocks_.resize(kMaxPoints / kBlockSize);
            head_ = 0;
            count_ = 0;
            resetBounds();
        }

        void resetBounds() noexcept
        {
            minX_ = std::numeric_limits<X>::max();
            maxX_ = std::numeric_limits<X>::lowest();
            minY_ = std::numeric_limits<Y>::max();
            maxY_ = std::numeric_limits<Y>::lowest();
        }

        void updateBounds(const Point &point) noexcept
        {
            minX_ = std::min(minX_, point.x);
            maxX_ = std::max(maxX_, point.x);
            minY_ = std::min(minY_, point.y);
            maxY_ = std::max(maxY_, point.y);
        }
    };
}


#endif
