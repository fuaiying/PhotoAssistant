#include "gallerymodel.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QImageReader>
#include <QDate>
#include <QDateTime>
#include <QSet>
#include <QTextStream>

GalleryModel::GalleryModel(QObject *parent)
    : QObject(parent)
{
}

bool GalleryModel::refresh(const QString &directory)
{
    QDir dir(directory);
    if (!dir.exists()) {
        return false;
    }
    m_directory = QDir::cleanPath(dir.absolutePath());

    static const QSet<QString> suffix = { QStringLiteral("jpg"), QStringLiteral("jpeg"),
                                          QStringLiteral("png"), QStringLiteral("bmp"),
                                          QStringLiteral("gif") };
    m_paths.clear();
    const QFileInfoList files = dir.entryInfoList(QDir::Files | QDir::Readable, QDir::Name);
    for (const QFileInfo &fi : files) {
        if (fi.fileName() == QStringLiteral("sources.txt")) {
            continue;
        }
        if (!suffix.contains(fi.suffix().toLower())) {
            continue;
        }
        // 真正解码一次：canRead() 只看文件头，伪装成 png 的坏图要靠 read() 才能发现。
        QImageReader reader(fi.absoluteFilePath());
        if (!reader.canRead() || reader.read().isNull()) {
            emit loadFailed(fi.absoluteFilePath());
            continue;
        }
        m_paths.append(fi.absoluteFilePath());
    }
    if (m_index >= m_paths.size()) {
        m_index = 0;
    }
    emit imagesChanged();
    return !m_paths.isEmpty();
}

int GalleryModel::count() const
{
    return m_paths.size();
}

int GalleryModel::currentIndex() const
{
    return m_index;
}

QString GalleryModel::imagePathAt(int index) const
{
    if (index < 0 || index >= m_paths.size()) {
        return QString();
    }
    return m_paths.at(index);
}

QString GalleryModel::currentImagePath() const
{
    return imagePathAt(m_index);
}

QString GalleryModel::directory() const
{
    return m_directory;
}

void GalleryModel::next()
{
    if (m_paths.isEmpty()) {
        return;
    }
    setCurrentIndex((m_index + 1) % m_paths.size());
}

void GalleryModel::previous()
{
    if (m_paths.isEmpty()) {
        return;
    }
    setCurrentIndex((m_index - 1 + m_paths.size()) % m_paths.size());
}

void GalleryModel::setCurrentIndex(int index)
{
    if (m_paths.isEmpty() || index < 0 || index >= m_paths.size() || index == m_index) {
        return;
    }
    m_index = index;
    emit currentIndexChanged(m_index);
}

// ---------------------------------------------------------------------------
// 素材维护
// ---------------------------------------------------------------------------

QString GalleryModel::uniqueFileName(const QString &srcPath) const
{
    const QFileInfo fi(srcPath);
    const QString stamp = QDateTime::currentDateTime().toString(QStringLiteral("yyyyMMdd_HHmmss_zzz"));
    const QString suffix = fi.suffix().isEmpty() ? QStringLiteral("png") : fi.suffix().toLower();
    const QString base = QStringLiteral("upload_%1").arg(stamp);
    QString name = base + QStringLiteral(".") + suffix;
    int seq = 1;
    while (QFile::exists(QDir(m_directory).filePath(name))) {
        name = QStringLiteral("%1_%2.%3").arg(base).arg(++seq).arg(suffix);
        if (seq > 1000) {
            break;
        }
    }
    return name;
}

bool GalleryModel::addImage(const QString &srcPath, QString *newPath, QString *error) const
{
    const QFileInfo src(srcPath);
    if (!src.exists() || !src.isFile()) {
        if (error) {
            *error = QStringLiteral("源文件不存在");
        }
        return false;
    }
    QDir dir(m_directory);
    if (!dir.exists() && !dir.mkpath(QStringLiteral("."))) {
        if (error) {
            *error = QStringLiteral("无法创建素材目录");
        }
        return false;
    }
    const QString fileName = uniqueFileName(srcPath);
    const QString dest = dir.filePath(fileName);
    if (!QFile::copy(srcPath, dest)) {
        if (error) {
            *error = QStringLiteral("复制文件失败");
        }
        return false;
    }
    appendSourceRecord(fileName);
    if (newPath) {
        *newPath = dest;
    }
    return true;
}

bool GalleryModel::removeCurrent(QString *removedPath, QString *error)
{
    const QString path = currentImagePath();
    if (path.isEmpty()) {
        if (error) {
            *error = QStringLiteral("当前没有图片");
        }
        return false;
    }
    const QFileInfo fi(path);
    if (!QFile::remove(path)) {
        if (error) {
            *error = QStringLiteral("删除文件失败，请确认文件未被占用");
        }
        return false;
    }
    removeSourceRecord(fi.fileName());
    if (removedPath) {
        *removedPath = path;
    }
    return true;
}

void GalleryModel::appendSourceRecord(const QString &fileName) const
{
    const QString path = QDir(m_directory).filePath(QStringLiteral("sources.txt"));
    QFile f(path);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text)) {
        return;
    }
    QTextStream ts(&f);
    ts.setCodec("UTF-8");
    const QString date = QDate::currentDate().toString(QStringLiteral("yyyy-MM-dd"));
    ts << fileName << QStringLiteral(" | 用户上传（本机文件） | 运行时通过“上传图片”加入 | 自有素材，供本课程项目使用 | ")
       << date << endl;
    f.close();
}

void GalleryModel::removeSourceRecord(const QString &fileName) const
{
    const QString path = QDir(m_directory).filePath(QStringLiteral("sources.txt"));
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return;
    }
    QTextStream in(&f);
    in.setCodec("UTF-8");
    QStringList lines;
    const QString needle = fileName + QStringLiteral(" |");
    while (!in.atEnd()) {
        const QString line = in.readLine();
        if (!line.startsWith(needle)) {
            lines << line;
        }
    }
    f.close();

    QFile out(path);
    if (out.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
        QTextStream ts(&out);
        ts.setCodec("UTF-8");
        Q_FOREACH (const QString &line, lines) {
            ts << line << endl;
        }
        out.close();
    }
}
