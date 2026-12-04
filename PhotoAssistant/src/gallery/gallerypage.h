#ifndef GALLERYPAGE_H
#define GALLERYPAGE_H

#include "basepage.h"

class GalleryModel;
class FullScreenView;
class QLabel;
class QTimer;
class QPushButton;
class QRadioButton;
class QSpinBox;
class QResizeEvent;

// =============================================================================
// GalleryPage —— 相册与轮播界面（B 负责）
// 职责：至少 3 张图片、自动/手动切换、轮播间隔可选、上传/删除、全屏查看。
// 关键验收点：onPageLeave() 必须停止 QTimer，否则离页还在轮播会被扣分。
// 边界：不 emit navigationRequested，不 include 其他业务页面；配置只读 AppSettings，
//       资源路径只读 ResourcePaths；坏图弹窗提示，绝不闪退。
// 独立测试：tests/harness/gallery_demo.cpp 只装配本页 + GalleryModel。
// =============================================================================

class GalleryPage : public BasePage
{
    Q_OBJECT

public:
    explicit GalleryPage(QWidget *parent = nullptr);
    ~GalleryPage();

    void onPageEnter() override;
    void onPageLeave() override;
    void applySettings(const AppSettings &settings) override;

private slots:
    void showNext();                        // 显示当前图（兼容骨架命名）
    void onLoadFailed(const QString &path); // 坏图弹窗，不闪退
    void toggleAutoPlay();                  // 自动轮播开关
    void applyInterval();                   // 5 / 10 / 自定义秒数
    void uploadImages();                    // 用户自行选择图片，坏图自动识别并拒收
    void deleteCurrentImage();              // 确认后删除当前图片并同步来源登记
    void showFullScreen();                  // 打开全屏查看器
    void reloadImages();                    // 重新扫描素材目录

private:
    QString photosDir() const;              // 通过 ResourcePaths 解析，不写死绝对路径
    void refreshImages();                   // 扫描 + 同步状态栏 + 显示
    void updateStatusText();
    void resizeEvent(QResizeEvent *event) override;

    GalleryModel *m_model;
    FullScreenView *m_fullView;
    QLabel *m_imageLabel;
    QLabel *m_statusLabel;
    QTimer *m_timer;
    QPushButton *m_prevButton;
    QPushButton *m_nextButton;
    QPushButton *m_playButton;
    QPushButton *m_uploadButton;
    QPushButton *m_deleteButton;
    QPushButton *m_fullButton;
    QPushButton *m_reloadButton;
    QRadioButton *m_radio5s;
    QRadioButton *m_radio10s;
    QRadioButton *m_radioCustom;
    QSpinBox *m_customSpin;
    int m_intervalSec;
    bool m_autoPlay;
};

#endif // GALLERYPAGE_H
