#include "resourcepaths.h"

#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QtGlobal>   // qgetenv

namespace {
QString g_assetsRoot;
QString g_lastError;

// 从 "key=value" 形式的参数中取出 assets 目录
QString assetsFromArguments(const QStringList &args)
{
    for (int i = 0; i < args.size(); ++i) {
        const QString &a = args.at(i);
        const QString prefix = QStringLiteral("--assets-dir=");
        if (a.startsWith(prefix)) {
            return a.mid(prefix.size());
        }
        if (a == QStringLiteral("--assets-dir") && i + 1 < args.size()) {
            return args.at(i + 1);
        }
    }
    return QString();
}
} // namespace

void ResourcePaths::initialize(const QStringList &appArguments)
{
    g_lastError.clear();

    QString root = assetsFromArguments(appArguments);
    if (root.isEmpty()) {
        root = QString::fromLocal8Bit(qgetenv("PHOTOASSISTANT_ASSETS"));
    }
    if (root.isEmpty()) {
        // 默认：可执行文件同级目录下的 assets（相对布局，无硬编码绝对路径）
        root = QDir(QCoreApplication::applicationDirPath()).filePath(QStringLiteral("assets"));
    }

    QDir dir(root);
    if (!dir.exists()) {
        // 兜底：尝试源码树布局（便于开发机直接运行而不落地绝对地址）
        const QString devPath = QDir(QCoreApplication::applicationDirPath())
                                    .filePath(QStringLiteral("../../assets"));
        if (QDir(devPath).exists()) {
            root = devPath;
        }
    }

    g_assetsRoot = QDir::cleanPath(root);
}

QString ResourcePaths::assetsRoot()
{
    return g_assetsRoot;
}

QString ResourcePaths::assetFilePath(const QString &relativeKey)
{
    g_lastError.clear();
    if (g_assetsRoot.isEmpty()) {
        g_lastError = QStringLiteral("资源根目录尚未初始化，请先调用 ResourcePaths::initialize()");
        return QString();
    }

    const QString full = QDir(g_assetsRoot).filePath(relativeKey);
    const QFileInfo info(full);
    if (!info.exists()) {
        g_lastError = QStringLiteral("资源不存在: ") + relativeKey;
        return QString();
    }
    return QDir::cleanPath(full);
}

QString ResourcePaths::qrc(const QString &relativeKey)
{
    QString key = relativeKey;
    while (key.startsWith(QLatin1Char('/'))) {
        key.remove(0, 1);
    }
    return QStringLiteral("qrc:/") + key;
}

QString ResourcePaths::lastError()
{
    return g_lastError;
}
