#ifndef CALENDARPAGE_H
#define CALENDARPAGE_H

#include "basepage.h"

// =============================================================================
// CalendarPage —— 日历页（A 负责）
// 职责：显示当月日历，支持跨月跨年切换与日期选择。
// 边界：只做日历，不处理任何媒体资源。
// =============================================================================

class CalendarPage : public BasePage
{
    Q_OBJECT

public:
    explicit CalendarPage(QWidget *parent = nullptr);

    void onPageEnter() override;   // TODO(A): 进入时定位到当前月
};

#endif // CALENDARPAGE_H
