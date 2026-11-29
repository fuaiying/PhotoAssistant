# =============================================================================
# video_demo.pro —— 视频模块独立测试工程（C 自测用，复核人 E）
# 目标：板端独立编译运行，单独测试播放/暂停/停止/错误恢复，不依赖 A/B/D。
# 复用：include src/video/video.pri，其中已声明 multimedia + multimediawidgets。
# =============================================================================

QT += core gui widgets

CONFIG += c++11
TEMPLATE = app
TARGET = video_demo

# 公共接口 + 视频模块（video.pri 会通过 QT += 补齐多媒体依赖）
include(../../src/common/common.pri)
include(../../src/video/video.pri)

SOURCES += video_demo.cpp
