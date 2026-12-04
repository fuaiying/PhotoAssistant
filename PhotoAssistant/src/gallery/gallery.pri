# gallery.pri —— 相册与轮播模块清单（B 维护）
# 独立 Demo 与主工程共用同一份源文件，避免两套代码不一致。
INCLUDEPATH += $$PWD

HEADERS += \
    $$PWD/gallerypage.h \
    $$PWD/gallerymodel.h \
    $$PWD/fullscreenview.h

SOURCES += \
    $$PWD/gallerypage.cpp \
    $$PWD/gallerymodel.cpp \
    $$PWD/fullscreenview.cpp
