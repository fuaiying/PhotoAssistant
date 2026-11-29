#ifndef BASEPAGE_H
#define BASEPAGE_H

#include <QWidget>

#include "pageid.h"
#include "appsettings.h"

// =============================================================================
// basepage.h —— 所有业务页面的公共基类（A 冻结接口，B/C/D 继承实现）
// -----------------------------------------------------------------------------
// 【这是全工程最关键的约定文件，M0 阶段接口已冻结，任何人不得擅自修改。】
//
// 为什么要它：
//   主窗口用 QStackedWidget 同时持有所有页面，切页时不销毁页面。因此需要一套
//   统一的“进入/离开”生命周期钩子，让页面在被显示/隐藏时自己启停定时器、播放器
//   等资源，避免 B 的轮播.timer 在 C 的视频页里空转。
//
// 成员说明与调用方式（B/C/D 必读）：
//   * onPageEnter()
//       由主窗口在切到本页“之后”自动调用。把“进入页面才开始”的逻辑放这里，
//       例如：B 启动轮播 QTimer、C 恢复视频、A 刷新主页时钟。
//       不要在这里 emit navigationRequested，也不要做耗时阻塞。
//   * onPageLeave()
//       由主窗口在切走本页“之前”自动调用。把“离开页面要停止”的逻辑放这里，
//       例如：B 停止轮播 timer（验收点：离页停止计时）、C 暂停视频、释放媒体。
//   * applySettings(const AppSettings&)
//       由主窗口在配置变更后广播给当前已装配的页面。页面据此更新自己的表现，
//       例如 B 读取 slideIntervalMs 调整轮播间隔、A 读取 wallpaper 更新背景。
//       基类给空实现，子类按需 override，且必须调用/兼容默认值。
//   * navigationRequested(PageId)  [signal]
//       页面内按钮（返回、入口）统一发这个信号请求跳转，主窗口连接后负责切页。
//       页面之间禁止互相 include / 直接调用，一切跳转走这个信号 → 解耦关键。
//
// 继承模板（B/C/D 照抄即可）：
//   class GalleryPage : public BasePage {
//       Q_OBJECT
//   public:
//       explicit GalleryPage(QWidget *parent = nullptr);
//       void onPageEnter() override;
//       void onPageLeave() override;
//       void applySettings(const AppSettings &s) override;
//   };
// =============================================================================

class BasePage : public QWidget
{
    Q_OBJECT

public:
    explicit BasePage(QWidget *parent = nullptr);
    virtual ~BasePage();

    // 页面被切入栈顶部时调用（切页之后）
    virtual void onPageEnter();

    // 页面即将被切走时调用（切页之前）
    virtual void onPageLeave();

    // 公共配置变化时的广播入口（默认空实现，子类按需重写）
    virtual void applySettings(const AppSettings &settings);

signals:
    // 请求主窗口跳转到目标页面；页面之间不直接通信，统一走这里
    void navigationRequested(PageId target);
};

#endif // BASEPAGE_H
