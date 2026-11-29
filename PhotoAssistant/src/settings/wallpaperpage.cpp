#include "wallpaperpage.h"

#include "settingsservice.h"

#include <QVBoxLayout>
#include <QLabel>

WallpaperPage::WallpaperPage(SettingsService *service, QWidget *parent)
    : BasePage(parent)
    , m_service(service)
{
    // TODO(D): 至少 2 张壁纸缩略图（QPushButton/QLabel），点击预览；
    //          "保存"→ AppSettings s = m_service->current(); s.wallpaperKey = key;
    //          m_service->update(s); 主页收到 settingsChanged 后更新背景。
    auto *layout = new QVBoxLayout(this);
    auto *title = new QLabel(QStringLiteral("壁纸（D：至少2张可选，待实现）"), this);
    title->setAlignment(Qt::AlignCenter);
    layout->addWidget(title);
}

void WallpaperPage::applySettings(const AppSettings &settings)
{
    m_currentKey = settings.wallpaperKey;
}

void WallpaperPage::onWallpaperSelected(int index)
{
    Q_UNUSED(index);
    // TODO(D): 映射到 wallpaper01/wallpaper02 并调用 m_service->update()
}
