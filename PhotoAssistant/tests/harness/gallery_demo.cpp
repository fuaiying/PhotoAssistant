// =============================================================================
// gallery_demo.cpp —— 相册模块独立演示入口（B 负责）
// 编译：在 tests/harness 下 qmake gallery_demo.pro && make，独立运行无需主程序。
// 自测清单（B 自己跑通再提 PR）：
//   1) 放至少 3 张图片到 assets/photos，能否加载并前后切换；
//   2) 自动轮播生效，离页（本 Demo 用关闭窗口模拟）timer 停止；
//   3) 故意放一张坏图，是否弹窗提示而不闪退（加分项）。
// =============================================================================

#include <QApplication>
#include "gallerypage.h"
#include "resourcepaths.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    ResourcePaths::initialize(app.arguments());

    GalleryPage page;
    page.setWindowTitle(QStringLiteral("相册模块独立测试 (B)"));
    page.resize(720, 620);
    // 独立 Demo 没有主窗口代为调用生命周期钩子，这里手动模拟"进入相册页"。
    // 正式主窗口中由 A 在 QStackedWidget 切页时调用，本行不会被执行。
    page.onPageEnter();
    page.show();

    return app.exec();
}
