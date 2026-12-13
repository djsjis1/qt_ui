# qt_ui

Qt Widgets 曲线控件（Qt 5.14.2 与 Qt 6.x 共用同一份源码）。

目录约定见 [ui/README.md](ui/README.md)。

## 组件

| 组件 | 说明 |
| --- | --- |
| `ui/curve` | 曲线控件（开发中）：固定容量环形点缓冲 `Points`（按块淘汰 + 块极值缓存）+ `CurveWidget`（绘制待实现）；演示入口 `ui/curve/main.cpp` |

## 构建

```powershell
cmake -B build -DCMAKE_PREFIX_PATH="<Qt 安装路径>"
cmake --build build --config Debug --target curve_demo
```
