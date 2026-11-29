#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include "pageid.h"
#include "appsettings.h"

class QStackedWidget;
class BasePage;
class SettingsService;

// =============================================================================
// MainWindow —— 应用框架与唯一路由中心（A 负责）
// -----------------------------------------------------------------------------
// 职责边界（严格遵守，答辩会问）：
//   * 负责：装配所有页面、用 QStackedWidget 管理显示、路由跳转、配置分发。
//   * 不负责：图片解码（B）、视频后端（C）、配置文件读写（D 的 Service）。
// 成员如何调用：
//   1) 各页面按钮发 navigationRequested(PageId) → 统一连到 navigateTo()。
//   2) navigateTo() 会先对旧页 onPageLeave()，再对新页 onPageEnter()，保证
//      B 的轮播 timer、C 的播放器在离页时一定停止（验收项）。
//   3) main.cpp 把 D 的 SettingsService::settingsChanged 连到 onSettingsChanged()，
//      再由本类广播 applySettings() 给每个页面；本类自己不读写 ini。
// =============================================================================

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    // settingsService 由 main.cpp 创建并注入，主窗口只做装配与信号中转，不读写 ini
    explicit MainWindow(SettingsService *settingsService, QWidget *parent = nullptr);
    ~MainWindow();

public slots:
    // 唯一的切页入口；pageId 越界时安全忽略，不会崩溃
    void navigateTo(PageId pageId);

    // 返回主页的便捷入口（触摸"返回"按钮统一调用）
    void goHome();

    // 配置变更广播：由 main.cpp 连接 D 的 settingsChanged 信号
    void onSettingsChanged(const AppSettings &settings);

private:
    void buildPages();              // 按 PageId 顺序装配页面
    void connectNavigation();      // 连接各页面导航信号
    BasePage *pageAt(PageId id) const;

    QStackedWidget *m_stack;
    SettingsService *m_settingsService;   // 不持有所有权，main.cpp 保证其生命周期
};

#endif // MAINWINDOW_H
