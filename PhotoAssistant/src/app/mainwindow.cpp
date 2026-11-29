#include "mainwindow.h"

#include <QStackedWidget>
#include <QVector>

#include "basepage.h"
// 装配中心可以直接引用各页面类；各业务页面之间仍然互不引用，保持解耦。
#include "homepage.h"
#include "calendarpage.h"
#include "gallerypage.h"
#include "videopage.h"
#include "settingspage.h"
#include "wallpaperpage.h"
#include "settingsservice.h"

MainWindow::MainWindow(SettingsService *settingsService, QWidget *parent)
    : QMainWindow(parent)
    , m_stack(new QStackedWidget(this))
    , m_settingsService(settingsService)
{
    setWindowTitle(QStringLiteral("智能电子相册 PhotoAssistant"));
    resize(800, 600);
    setCentralWidget(m_stack);   // 堆叠窗口作为唯一中央区域：切页不新建窗口

    buildPages();
    connectNavigation();

    navigateTo(PageId::Home);    // 启动进入主页
}

MainWindow::~MainWindow()
{
}

void MainWindow::buildPages()
{
    // 【重要】addWidget 顺序必须与 PageId 枚举顺序严格一一对应。
    //   Home=0, Calendar=1, Gallery=2, Video=3, Settings=4, Wallpaper=5
    m_stack->addWidget(new HomePage(this));
    m_stack->addWidget(new CalendarPage(this));
    m_stack->addWidget(new GalleryPage(this));
    m_stack->addWidget(new VideoPage(this));
    m_stack->addWidget(new SettingsPage(m_settingsService, this));
    m_stack->addWidget(new WallpaperPage(m_settingsService, this));
}

void MainWindow::connectNavigation()
{
    // 所有页面统一通过 navigationRequested 请求跳转，主窗口是唯一路由中心。
    const int count = m_stack->count();
    for (int i = 0; i < count; ++i) {
        BasePage *page = qobject_cast<BasePage *>(m_stack->widget(i));
        if (page) {
            connect(page, &BasePage::navigationRequested,
                    this, &MainWindow::navigateTo);
        }
    }
}

BasePage *MainWindow::pageAt(PageId id) const
{
    const int index = static_cast<int>(id);
    if (index < 0 || index >= m_stack->count()) {
        return nullptr;
    }
    return qobject_cast<BasePage *>(m_stack->widget(index));
}

void MainWindow::navigateTo(PageId pageId)
{
    BasePage *target = pageAt(pageId);
    if (!target) {
        return;   // 越界保护：忽略非法页面号，不崩溃
    }
    if (m_stack->currentWidget() == target) {
        return;   // 已经是当前页，避免重复 enter/leave
    }

    // 离开旧页 → 切页 → 进入新页
    BasePage *current = qobject_cast<BasePage *>(m_stack->currentWidget());
    if (current) {
        current->onPageLeave();
    }
    m_stack->setCurrentWidget(target);
    target->onPageEnter();
}

void MainWindow::goHome()
{
    navigateTo(PageId::Home);
}

void MainWindow::onSettingsChanged(const AppSettings &settings)
{
    // 把最新配置广播给所有已装配页面，各页面自行 applySettings。
    const int count = m_stack->count();
    for (int i = 0; i < count; ++i) {
        BasePage *page = qobject_cast<BasePage *>(m_stack->widget(i));
        if (page) {
            page->applySettings(settings);
        }
    }
}
