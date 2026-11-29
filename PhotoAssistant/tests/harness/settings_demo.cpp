// =============================================================================
// settings_demo.cpp —— 设置与壁纸模块独立演示入口（D 负责）
// 编译：在 tests/harness 下 qmake settings_demo.pro && make，独立运行。
// 自测清单（D 自己跑通再提 PR）：
//   1) 默认值稳定；修改轮播模式/间隔能生效并打印；
//   2) 输入非法值（负数/超范围）被拦截，配置不被覆盖（加分项）；
//   3) 检查生成的 settings.ini 位于用户可写目录，非开发机绝对路径硬编码。
// =============================================================================

#include <QApplication>
#include <QDebug>
#include "settingsservice.h"
#include "settingspage.h"
#include "resourcepaths.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    ResourcePaths::initialize(app.arguments());

    // 打印配置变化，便于独立检查（无需 B/C 页面）
    SettingsService service;
    QObject::connect(&service, &SettingsService::settingsChanged,
                     [](const AppSettings &s) {
        qDebug() << "settingsChanged => interval=" << s.slideIntervalMs
                 << " autoPlay=" << s.autoPlay
                 << " loopMode=" << s.loopMode
                 << " volume=" << s.volume
                 << " wallpaper=" << s.wallpaperKey;
    });
    service.load();

    SettingsPage page(&service);
    page.setWindowTitle(QStringLiteral("设置模块独立测试 (D)"));
    page.resize(480, 360);
    page.show();

    return app.exec();
}
