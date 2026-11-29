# =============================================================================
# PhotoAssistant.pro —— 题目二「智能电子相册」主工程 (RK3288 / Qt5 Widgets)
# -----------------------------------------------------------------------------
# 负责人：E（平台/构建/集成）。其他成员不要改本文件，模块改动请改各自 .pri。
# 约定：
#   1) 只用相对路径与 $$PWD，严禁出现开发机绝对路径。
#   2) 各模块源文件由模块自己的 .pri 登记，主工程只负责 include 汇总。
#   3) 测试 Demo 的 main() 不加入本工程，保证主程序入口唯一。
# =============================================================================

QT += core gui widgets multimedia multimediawidgets

CONFIG += c++11

TARGET = PhotoAssistant
TEMPLATE = app

# 把公共头文件目录暴露给所有模块（common.pri 内部用 $$PWD，天然安全）
include(src/common/common.pri)

# 各功能模块的 qmake 清单（E 只做汇总，不替别人写源文件列表）
include(src/app/app.pri)
include(src/home/home.pri)
include(src/gallery/gallery.pri)
include(src/video/video.pri)
include(src/settings/settings.pri)

# 唯一程序入口
SOURCES += src/main.cpp

# 资源（qrc 内只使用相对路径前缀，不写死磁盘路径）
RESOURCES += resources.qrc
