# =============================================================================
# settings_demo.pro —— 设置与壁纸模块独立测试工程（D 自测用，复核人 A）
# 目标：无需 B/C 页面也能运行，输出配置变化供独立检查。
# 复用：include src/settings/settings.pri，与主工程共用同一份源码。
# =============================================================================

QT += core gui widgets

CONFIG += c++11
TEMPLATE = app
TARGET = settings_demo

include(../../src/common/common.pri)
include(../../src/settings/settings.pri)

SOURCES += settings_demo.cpp
