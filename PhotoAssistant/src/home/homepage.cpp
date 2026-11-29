#include "homepage.h"

#include <QVBoxLayout>
#include <QLabel>

HomePage::HomePage(QWidget *parent)
    : BasePage(parent)
{
    // TODO(A): 用 QLabel + QTimer 显示走动的日期时间；
    //          用 QPushButton 做相册/视频/设置入口，clicked 里
    //          emit navigationRequested(PageId::Gallery) 等。
    //          壁纸背景在 applySettings() 中据 key 更新。
    auto *layout = new QVBoxLayout(this);
    auto *title = new QLabel(QStringLiteral("主页（A：时间/入口/壁纸，待实现）"), this);
    title->setAlignment(Qt::AlignCenter);
    layout->addWidget(title);
}

void HomePage::onPageEnter()
{
    // TODO(A): 启动 QTimer 每秒刷新时间
}

void HomePage::onPageLeave()
{
    // TODO(A): 停止 QTimer
}

void HomePage::applySettings(const AppSettings &settings)
{
    // TODO(A): settings.wallpaperKey 变化 → 通过 ResourcePaths 解析并更新背景
    m_wallpaperKey = settings.wallpaperKey;
}
