// =============================================================================
// video_demo.cpp —— 视频模块独立演示入口（C 负责）
// 编译：在 tests/harness 下 qmake video_demo.pro && make，独立运行无需主程序。
// 自测清单（C 自己跑通再提 PR）：
//   1) assets/videos/demo.mp4 实板可解码播放；
//   2) 播放/暂停/停止按钮状态正确；
//   3) 故意放坏视频 → 弹窗报错 → 再放好视频能恢复（错误恢复，加分项）；
//   4) 终端保留 Qt/GStreamer 排查日志到 management/audit/。
// =============================================================================

#include <QApplication>
#include "videopage.h"
#include "resourcepaths.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    ResourcePaths::initialize(app.arguments());

    VideoPage page;
    page.setWindowTitle(QStringLiteral("视频模块独立测试 (C)"));
    page.resize(640, 480);
    page.show();

    return app.exec();
}
