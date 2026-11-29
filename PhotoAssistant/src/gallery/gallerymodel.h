#ifndef GALLERYMODEL_H
#define GALLERYMODEL_H

#include <QObject>
#include <QStringList>

// =============================================================================
// GalleryModel —— 图片发现与当前索引（B 负责）
// 职责：只管理图片列表与当前索引，绝不操作其他页面（验收/复核点）。
// 边界：不 emit navigationRequested，不引用任何别的模块；坏图/空目录可恢复。
// 调用方式：GalleryPage 持有本类；refresh() 扫描目录，currentImagePath() 取图。
// =============================================================================

class GalleryModel : public QObject
{
    Q_OBJECT

public:
    explicit GalleryModel(QObject *parent = nullptr);

    // 从指定目录刷新图片列表（空目录返回 false，不会崩溃）
    bool refresh(const QString &directory);

    // 图片总数 / 当前索引 / 按索引取绝对路径（不存在返回空串）
    int count() const;
    int currentIndex() const;
    QString currentImagePath() const;

public slots:
    void next();      // 下一张（越界回绕）
    void previous();  // 上一张（越界回绕）
    void setCurrentIndex(int index);

signals:
    void imagesChanged();
    void currentIndexChanged(int index);
    void loadFailed(const QString &path);   // 坏图提示：UI 弹窗，禁止闪退

private:
    QStringList m_paths;
    int m_index = 0;
};

#endif // GALLERYMODEL_H
