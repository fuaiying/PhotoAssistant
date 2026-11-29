#ifndef SETTINGSSERVICE_H
#define SETTINGSSERVICE_H

#include <QObject>
#include "appsettings.h"

// =============================================================================
// SettingsService —— 配置读取/校验/保存/通知（D 负责）
// 职责：唯一负责配置文件读写的类；默认值稳定；非法值不覆盖原配置；对外发
//       settingsChanged，主窗口连接后广播给所有页面。
// 边界：不继承页面、不操作 UI 控件；A 的主窗口不写 ini（由本类集中负责）。
// 调用：
//   SettingsService s; s.load();
//   connect(&s, &SettingsService::settingsChanged, &w, &MainWindow::onSettingsChanged);
//   s.update(newSettings);   // 内部校验通过才保存并发信号
// =============================================================================

class SettingsService : public QObject
{
    Q_OBJECT

public:
    explicit SettingsService(QObject *parent = nullptr);

    // 从用户可写目录读取配置；文件不存在则写入并采用默认值
    void load();

    // 当前配置快照（只读）
    AppSettings current() const;

public slots:
    // 校验并应用新配置；非法值返回 false 且不覆盖原配置（验收项）
    bool update(const AppSettings &incoming);

signals:
    // 配置成功变更后发出，携带最新快照
    void settingsChanged(const AppSettings &settings);
    // 配置读写失败时提示（不闪退）
    void errorOccurred(const QString &message);

private:
    bool isValid(const AppSettings &s) const;   // 范围校验：interval 500..60000, volume 0..100
    QString configPath() const;                 // 用户可写目录，非绝对路径硬编码

    AppSettings m_current;
};

#endif // SETTINGSSERVICE_H
