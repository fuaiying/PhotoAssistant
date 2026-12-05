# =============================================================================
# qt_smoke.pro —— 板端冒烟测试工程（E 维护，M0 首交付）
# 用法（板端）：
#   mkdir -p build-smoke && cd build-smoke
#   qmake ../tools/qt_smoke/qt_smoke.pro && make -j2
#   ./qt_smoke            （或 ./qt_smoke --assets-dir=/path/to/assets）
# =============================================================================

QT += core gui widgets multimedia multimediawidgets

CONFIG += c++11
TEMPLATE = app
TARGET = qt_smoke

# 复用公共接口层（含 ResourcePaths 路径解析——顺带在板端验证它）
include(../../src/common/common.pri)

SOURCES += main.cpp
