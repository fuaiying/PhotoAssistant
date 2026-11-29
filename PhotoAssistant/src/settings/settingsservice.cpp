#include "settingsservice.h"

#include <QSettings>
#include <QStandardPaths>
#include <QDir>

SettingsService::SettingsService(QObject *parent)
    : QObject(parent)
    , m_current(AppSettings::defaults())
{
}

void SettingsService::load()
{
    // 用户可写目录：QStandardPaths 自动适配开发机与板端，无需硬编码绝对路径。
    QSettings settings(configPath(), QSettings::IniFormat);
    m_current.slideIntervalMs = settings.value(QStringLiteral("slideIntervalMs"),
                                               m_current.slideIntervalMs).toInt();
    m_current.autoPlay        = settings.value(QStringLiteral("autoPlay"),
                                               m_current.autoPlay).toBool();
    m_current.loopMode        = settings.value(QStringLiteral("loopMode"),
                                               m_current.loopMode).toInt();
    m_current.volume          = settings.value(QStringLiteral("volume"),
                                               m_current.volume).toInt();
    m_current.wallpaperKey    = settings.value(QStringLiteral("wallpaperKey"),
                                               m_current.wallpaperKey).toString();

    if (!isValid(m_current)) {                 // 读到的值非法 → 回落默认，不崩溃
        m_current = AppSettings::defaults();
    }
    emit settingsChanged(m_current);
}

AppSettings SettingsService::current() const
{
    return m_current;
}

bool SettingsService::update(const AppSettings &incoming)
{
    if (!isValid(incoming)) {                   // 非法值不覆盖原配置（验收项）
        emit errorOccurred(QStringLiteral("配置值非法，已忽略本次修改"));
        return false;
    }
    m_current = incoming;

    QSettings settings(configPath(), QSettings::IniFormat);
    settings.setValue(QStringLiteral("slideIntervalMs"), m_current.slideIntervalMs);
    settings.setValue(QStringLiteral("autoPlay"), m_current.autoPlay);
    settings.setValue(QStringLiteral("loopMode"), m_current.loopMode);
    settings.setValue(QStringLiteral("volume"), m_current.volume);
    settings.setValue(QStringLiteral("wallpaperKey"), m_current.wallpaperKey);
    settings.sync();

    emit settingsChanged(m_current);
    return true;
}

bool SettingsService::isValid(const AppSettings &s) const
{
    if (s.slideIntervalMs < 500 || s.slideIntervalMs > 60000) {
        return false;
    }
    if (s.volume < 0 || s.volume > 100) {
        return false;
    }
    if (s.loopMode < 0 || s.loopMode > 1) {
        return false;
    }
    return true;
}

QString SettingsService::configPath() const
{
    const QString dir = QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation);
    QDir().mkpath(dir);
    return QDir(dir).filePath(QStringLiteral("settings.ini"));
}
