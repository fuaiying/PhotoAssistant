#ifndef HOMEPAGE_H
#define HOMEPAGE_H

#include "basepage.h"

// =============================================================================
// HomePage —— 系统主页（A 负责）
// 职责：显示时间/日期、各模块入口、壁纸背景；触摸入口发 navigationRequested。
// 边界：不碰图片解码（B）、视频（C）、配置读写（D）。
// =============================================================================

class HomePage : public BasePage
{
    Q_OBJECT

public:
    explicit HomePage(QWidget *parent = nullptr);

    void onPageEnter() override;   // 进入主页：启动时钟刷新
    void onPageLeave() override;   // 离开主页：停止时钟
    void applySettings(const AppSettings &settings) override; // 壁纸变化更新背景

private:
    QString m_wallpaperKey;        // 当前壁纸标识（相对 key，非绝对路径）
};

#endif // HOMEPAGE_H
