#include "basepage.h"

BasePage::BasePage(QWidget *parent)
    : QWidget(parent)
{
}

BasePage::~BasePage()
{
}

// 默认空实现：子类按需 override，不要在这里写业务逻辑。
void BasePage::onPageEnter()
{
}

void BasePage::onPageLeave()
{
}

void BasePage::applySettings(const AppSettings &settings)
{
    Q_UNUSED(settings);
}
