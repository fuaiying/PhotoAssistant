#ifndef SETTINGSPAGE_H
#define SETTINGSPAGE_H

#include "basepage.h"

class SettingsService;

// =============================================================================
// SettingsPage —— 系统设置页（D 负责）
// 职责：修改轮播模式（顺序/随机）与至少 1 项播放参数（轮播间隔/音量），实际应用生效。
// 边界：只调用 SettingsService::update() 落盘；不自己拼 ini 路径。
// 独立测试：tests/harness/settings_demo.cpp 装配本页 + SettingsService，输出配置变化。
// =============================================================================

class SettingsPage : public BasePage
{
    Q_OBJECT

public:
    explicit SettingsPage(SettingsService *service, QWidget *parent = nullptr);

    void applySettings(const AppSettings &settings) override;   // 回填控件

private slots:
    void onApplyClicked();     // TODO(D): 收集控件值 → service->update()

private:
    SettingsService *m_service;   // 外部注入（main.cpp 创建），本页不持有所有权
};

#endif // SETTINGSPAGE_H
