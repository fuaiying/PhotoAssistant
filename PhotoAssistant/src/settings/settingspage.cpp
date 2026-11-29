#include "settingspage.h"

#include "settingsservice.h"

#include <QVBoxLayout>
#include <QLabel>

SettingsPage::SettingsPage(SettingsService *service, QWidget *parent)
    : BasePage(parent)
    , m_service(service)
{
    // TODO(D): 用 QComboBox 选轮播模式、QSpinBox 调间隔/音量；
    //          "应用"按钮 clicked → onApplyClicked() → m_service->update()。
    //          非法值由 Service 拦截并弹窗，本页不覆盖原配置。
    auto *layout = new QVBoxLayout(this);
    auto *title = new QLabel(QStringLiteral("设置（D：轮播模式/播放参数，待实现）"), this);
    title->setAlignment(Qt::AlignCenter);
    layout->addWidget(title);
}

void SettingsPage::applySettings(const AppSettings &settings)
{
    // TODO(D): 把 settings 回填到控件，保证与其他页面一致
    Q_UNUSED(settings);
}

void SettingsPage::onApplyClicked()
{
    // TODO(D): AppSettings s = m_service->current(); 修改字段后 m_service->update(s);
}
