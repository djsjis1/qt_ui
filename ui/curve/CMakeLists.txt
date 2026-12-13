# 曲线控件（重做版）：最小骨架，Qt 5.14.2 / Qt 6.x 通用
set(CURVE_SOURCES
    types.hpp
    Points.h
    CurveWidget.h
    CurveWidget.cpp
)

if(QT_VERSION_MAJOR GREATER_EQUAL 6)
    qt_add_library(curve STATIC ${CURVE_SOURCES})
else()
    add_library(curve STATIC ${CURVE_SOURCES})
endif()

# 组件以源码形式被上层使用：头文件目录 PUBLIC 导出，使用方直接 #include "CurveWidget.h"
target_include_directories(curve PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(curve PUBLIC Qt${QT_VERSION_MAJOR}::Widgets)

if(MSVC)
    target_compile_options(curve PRIVATE /utf-8)
endif()

# 演示入口：定时器造数写入 Points，CurveWidget 定时重绘
if(QT_VERSION_MAJOR GREATER_EQUAL 6)
    qt_add_executable(curve_demo main.cpp)
else()
    add_executable(curve_demo main.cpp)
endif()

target_link_libraries(curve_demo PRIVATE Qt${QT_VERSION_MAJOR}::Widgets curve)

if(MSVC)
    target_compile_options(curve_demo PRIVATE /utf-8)
endif()

set_target_properties(curve_demo PROPERTIES
    WIN32_EXECUTABLE ON
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
