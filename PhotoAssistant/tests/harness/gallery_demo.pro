# =============================================================================
# gallery_demo.pro —— 相册模块独立测试工程（B 自测用，复核人 D）
# 目标：不依赖 A 的主窗口、不依赖 C/D，单独 qmake && make 就能跑。
# 复用：include 的是 src/gallery/gallery.pri，与主工程同一份源码，杜绝两套实现。
# =============================================================================

QT += core gui widgets

CONFIG += c++11
TEMPLATE = app
TARGET = gallery_demo

# 公共接口 + 相册模块（$$PWD 相对路径，无开发机绝对路径）
include(../../src/common/common.pri)
include(../../src/gallery/gallery.pri)

SOURCES += gallery_demo.cpp
