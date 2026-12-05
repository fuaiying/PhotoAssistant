# =============================================================================
# platform.pri —— 资源路径代码清单（E03，E 维护）
# 用途：只含 ResourcePaths 一套（头文件+实现），供各独立 demo 按需引用，
#       不想连带 BasePage/AppSettings 时用它，替代 include(common.pri)。
# 用法：在 demo 的 .pro 中  include(../../src/common/platform.pri)
# =============================================================================

INCLUDEPATH += $$PWD

HEADERS += $$PWD/resourcepaths.h
SOURCES += $$PWD/resourcepaths.cpp
