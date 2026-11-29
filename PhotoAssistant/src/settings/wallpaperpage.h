#ifndef WALLPAPERPAGE_H
#define WALLPAPERPAGE_H

#include "basepage.h"

class SettingsService;

// =============================================================================
// WallpaperPage —— 壁纸选择与预览（D 负责）
// 职责：至少 2 张壁纸可选；保存后主页背景正确更新（通过 Service 发配置变更）。
// 边界：壁纸用相对 key（如 wallpaper01），实际路径由 ResourcePaths 解析。
// =============================================================================

class WallpaperPage : public BasePage
{
    Q_OBJECT

public:
    explicit WallpaperPage(SettingsService *service, QWidget *parent = nullptr);

    void applySettings(const AppSettings &settings) override;

private slots:
    void onWallpaperSelected(int index);  // TODO(D): 选中 → 预览 → 保存 key

private:
    SettingsService *m_service;
    QString m_currentKey;
};

#endif // WALLPAPERPAGE_H
