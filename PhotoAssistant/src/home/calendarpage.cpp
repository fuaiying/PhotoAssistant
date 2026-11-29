#include "calendarpage.h"

#include <QVBoxLayout>
#include <QLabel>

CalendarPage::CalendarPage(QWidget *parent)
    : BasePage(parent)
{
    // TODO(A): QCalendarWidget 或自绘网格；"上一月/下一月"按钮切换；
    //          返回按钮 emit navigationRequested(PageId::Home)。
    auto *layout = new QVBoxLayout(this);
    auto *title = new QLabel(QStringLiteral("日历（A：当月/跨月切换，待实现）"), this);
    title->setAlignment(Qt::AlignCenter);
    layout->addWidget(title);
}

void CalendarPage::onPageEnter()
{
    // TODO(A): 跳转到系统当前年月
}
