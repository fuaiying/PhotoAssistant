#include <QApplication>

#include "mainwindow.h"
#include "resourcepaths.h"
#include "settingsservice.h"

// =============================================================================
// 程序唯一入口（A 负责）
// 初始化顺序有讲究：
//   1) QApplication 必须先创建（ResourcePaths 内部依赖 applicationDirPath）。
//   2) ResourcePaths::initialize() 解析资源根目录，全工程只此一处。
//   3) SettingsService 读取用户配置（不写死路径，写到用户可写目录）。
//   4) MainWindow 装配页面；把配置变更信号连到主窗口广播槽。
//   5) 展示主窗口，程序不新建第二个窗口（验收项：导航无重复窗口）。
// =============================================================================

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setOrganizationName(QStringLiteral("EmbeddedCourseDesign"));
    app.setApplicationName(QStringLiteral("PhotoAssistant"));

    ResourcePaths::initialize(app.arguments());

    SettingsService settingsService;
    settingsService.load();

    MainWindow window(&settingsService);
    // 配置变化 → 主窗口广播 applySettings 给各页面
    QObject::connect(&settingsService, &SettingsService::settingsChanged,
                     &window, &MainWindow::onSettingsChanged);

    window.show();
    return app.exec();
}
