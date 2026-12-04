#ifndef GALLERYMODEL_H
#define GALLERYMODEL_H

#include <QObject>
#include <QStringList>

// =============================================================================
// GalleryModel —— 图片发现、当前索引与素材维护（B 负责）
// 职责：只管理图片列表、当前索引以及素材目录内的文件增删；绝不操作其他页面。
// 边界：不 emit navigationRequested，不引用任何别的模块；坏图/空目录可恢复。
// 调用方式：GalleryPage 持有本类；refresh() 扫描目录，currentImagePath() 取图。
//           上传/删除通过 addImage()/removeCurrent() 完成并同步 sources.txt。
// =============================================================================

class GalleryModel : public QObject
{
    Q_OBJECT

public:
    explicit GalleryModel(QObject *parent = nullptr);

    // 从指定目录刷新图片列表（空目录返回 false，不会崩溃）。
    // 用 QImageReader::read() 真正解码一次：坏图 emit loadFailed(path) 且不入列。
    bool refresh(const QString &directory);

    int count() const;
    int currentIndex() const;
    QString imagePathAt(int index) const;
    QString currentImagePath() const;
    QString directory() const;

    // 上传：复制 srcPath 到素材目录（自动改名防覆盖）并登记 sources.txt。
    // 坏图检测由 UI 层完成并弹窗；此处只负责落盘与登记。
    bool addImage(const QString &srcPath, QString *newPath, QString *error) const;

    // 删除当前图片：删除物理文件并移除 sources.txt 对应登记行。
    bool removeCurrent(QString *removedPath, QString *error);

public slots:
    void next();
    void previous();
    void setCurrentIndex(int index);

signals:
    void imagesChanged();
    void currentIndexChanged(int index);
    void loadFailed(const QString &path);

private:
    void appendSourceRecord(const QString &fileName) const;
    void removeSourceRecord(const QString &fileName) const;
    QString uniqueFileName(const QString &srcPath) const;

    QStringList m_paths;
    int m_index = 0;
    QString m_directory;
};

#endif // GALLERYMODEL_H
