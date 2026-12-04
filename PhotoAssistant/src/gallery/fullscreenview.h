#ifndef FULLSCREENVIEW_H
#define FULLSCREENVIEW_H

#include <QWidget>

class GalleryModel;
class QLabel;
class QPushButton;
class QKeyEvent;
class QMouseEvent;
class QResizeEvent;

// =============================================================================
// FullScreenView —— 相册全屏查看器（B 负责）
// 无边框全屏显示当前图片；Esc / 双击 / 按钮均可退出；左右方向键切换。
// 与主页面共享同一个 GalleryModel，因此翻页状态天然同步，不新增一套数据源。
// 被主窗口以 QStackedWidget 管理时仍可独立 showFullScreen()，不依赖其他页面。
// =============================================================================

class FullScreenView : public QWidget
{
    Q_OBJECT

public:
    explicit FullScreenView(GalleryModel *model, QWidget *parent = nullptr);
    ~FullScreenView();

public slots:
    void updateImage();

signals:
    void viewerClosed();

private slots:
    void showNext();
    void showPrevious();
    void closeView();

protected:
    void keyPressEvent(QKeyEvent *event) override;
    void mouseDoubleClickEvent(QMouseEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    GalleryModel *m_model;
    QLabel *m_imageLabel;
    QLabel *m_hintLabel;
    QPushButton *m_exitButton;
};

#endif // FULLSCREENVIEW_H
