#ifndef SETTINGSPAGE_H
#define SETTINGSPAGE_H

#include "basepage.h"

class SettingsService;

// =============================================================================
// SettingsPage —— 系统设置页（D 负责）
// 职责：修改轮播模式、播放参数
// 边界：只调用 SettingsService::update() 落盘；非法值由 Service 拦截弹窗，本页不覆盖原配置
// 独立测试：tests/settings_demo.cpp 构造本页 + SettingsService 进行界面测试
// =============================================================================
class SettingsPage : public BasePage
{
    Q_OBJECT

public:
    explicit SettingsPage(SettingsService *service, QWidget *parent = nullptr);

    void applySettings(const AppSettings &settings) override;   // 回填控件

private slots:
    void onApplyClicked();     // 应用按钮触发：收集控件 → m_service->update()

private:
    SettingsService *m_service = nullptr;
};

#endif // SETTINGSPAGE_H
