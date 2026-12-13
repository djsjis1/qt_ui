/**
 * @file types.hpp
 * @brief curve 组件的公共值类型：定宽整数短名与基础数据结构
 *
 * int32 / int64 是 std::int32_t / std::int64_t 的短名，位数由
 * static_assert 编译期锁死；不重定义标准类型名 int32_t / int64_t，
 * 避免与 <cstdint> 撞名。
 */

#ifndef TYPES_HPP
#define TYPES_HPP

#include <cstdint>
#include <limits>

namespace curve {


    /// 定宽整数短名：类型名里的数字即位数承诺，跨平台不再依赖 int/long 的实际宽度
using int8 = std::int8_t;
using int16 = std::int16_t;
using int32 = std::int32_t;
using int64 = std::int64_t;
using uint8 = std::uint8_t;
using uint16 = std::uint16_t;
using uint32 = std::uint32_t;
using uint64 = std::uint64_t;


// 平台宽度复核：不符直接编译失败，而不是运行时溢出
static_assert(sizeof(int8) == 1, "int8 must be 1 byte");
static_assert(sizeof(int16) == 2, "int16 must be 2 bytes");
static_assert(sizeof(int32) == 4, "int32 must be 4 bytes");
static_assert(sizeof(int64) == 8, "int64 must be 8 bytes");


template <typename X, typename Y>
struct Point
{
    X x{};
    Y y{};
};



/// 块缓存/范围结果：一个块的 x/y 范围；minX > maxX 表示空（尚无点）
template <typename X, typename Y>
struct BlockBounds
{
    X minX{std::numeric_limits<X>::max()};
    X maxX{std::numeric_limits<X>::lowest()};
    Y minY{std::numeric_limits<Y>::max()};
    Y maxY{std::numeric_limits<Y>::lowest()};
    // Y firstY{};
    // Y lastY{};
};

}  // namespace curve



#endif