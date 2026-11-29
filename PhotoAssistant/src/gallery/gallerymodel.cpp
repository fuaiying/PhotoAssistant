#include "gallerymodel.h"

#include <QDir>
#include <QFileInfo>
#include <QImageReader>
#include <QSet>

GalleryModel::GalleryModel(QObject *parent)
    : QObject(parent)
{
}

bool GalleryModel::refresh(const QString &directory)
{
    // TODO(B): 用 QDir 扫描目录，QImageReader::canRead() 过滤坏图；
    //          坏图 emit loadFailed(path) 供 UI 提示；空目录返回 false。
    QDir dir(directory);
    if (!dir.exists()) {
        return false;
    }
    static const QSet<QString> suffix = { QStringLiteral("jpg"), QStringLiteral("jpeg"),
                                          QStringLiteral("png"), QStringLiteral("bmp") };
    m_paths.clear();
    const QFileInfoList files = dir.entryInfoList(QDir::Files | QDir::Readable, QDir::Name);
    for (const QFileInfo &fi : files) {
        if (!suffix.contains(fi.suffix().toLower())) {
            continue;
        }
        QImageReader reader(fi.absoluteFilePath());
        if (!reader.canRead()) {             // 坏图：提示但不加入列表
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

QString GalleryModel::currentImagePath() const
{
    if (m_paths.isEmpty() || m_index < 0 || m_index >= m_paths.size()) {
        return QString();
    }
    return m_paths.at(m_index);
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
