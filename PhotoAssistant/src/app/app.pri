# app.pri —— 主窗口/应用框架模块清单（A 维护）
# 注意：app 模块需要 include 各业务页面头，因此依赖各模块的 INCLUDEPATH；
#       主 .pro 中已按 common→app→home→gallery→video→settings 顺序 include，
#       qmake 的 INCLUDEPATH 是全局累加的，编译期都能找到头文件。

INCLUDEPATH += $$PWD

HEADERS += \
    $$PWD/mainwindow.h

SOURCES += \
    $$PWD/mainwindow.cpp
