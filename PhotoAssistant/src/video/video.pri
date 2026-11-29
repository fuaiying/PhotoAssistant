# video.pri —— 视频模块清单（C 维护）
# 任务单 C05 明确要求：声明 multimedia 和 multimediawidgets 依赖。
QT += multimedia multimediawidgets

INCLUDEPATH += $$PWD

HEADERS += \
    $$PWD/videopage.h \
    $$PWD/videoplayer.h

SOURCES += \
    $$PWD/videopage.cpp \
    $$PWD/videoplayer.cpp
