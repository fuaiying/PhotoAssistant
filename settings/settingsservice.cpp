#include "settingsservice.h"

#include <QSettings>
#include <QStandardPaths>
#include <QDir>
#include <QDebug>
#include <QCoreApplication>

SettingsService::SettingsService(QObject *parent)
    : QObject(parent)
    , m_current(AppSettings::defaults())
{
}

void SettingsService::load()
{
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

    if (!isValid(m_current))
    {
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
    qDebug() << ">>> update 函数被调用了！";
    qDebug() << "slideIntervalMs:" << incoming.slideIntervalMs
             << " volume:" << incoming.volume
             << " loopMode:" << incoming.loopMode;

    if (!isValid(incoming))
    {
        qDebug() << "【调试】非法值，直接返回，不保存";
        emit errorOccurred(QStringLiteral("配置值非法，已忽略本次修改"));
        return false;
    }
    qDebug() << "【调试】合法，准备写入ini";
    m_current = incoming;

    QSettings settings(configPath(), QSettings::IniFormat);
    settings.setValue(QStringLiteral("slideIntervalMs"), m_current.slideIntervalMs);
    settings.setValue(QStringLiteral("autoPlay"), m_current.autoPlay);
    settings.setValue(QStringLiteral("loopMode"), m_current.loopMode);
    settings.setValue(QStringLiteral("volume"), m_current.volume);
    settings.setValue(QStringLiteral("wallpaperKey"), m_current.wallpaperKey);
    settings.sync();
    qDebug() << "【调试】写入完成，status=" << settings.status();

    emit settingsChanged(m_current);
    return true;
}

bool SettingsService::isValid(const AppSettings &s) const
{
    if (s.slideIntervalMs < 500 || s.slideIntervalMs > 60000)
    {
        return false;
    }
    if (s.volume < 0 || s.volume > 100)
    {
        return false;
    }
    if (s.loopMode < 0 || s.loopMode > 1)
    {
        return false;
    }
    return true;
}

QString SettingsService::configPath() const
{
    const QString dir = QCoreApplication::applicationDirPath();
    QString path = QDir(dir).filePath(QStringLiteral("settings.ini"));
    qDebug() << "===== ini完整路径 =====" << path;
    return path;
}
