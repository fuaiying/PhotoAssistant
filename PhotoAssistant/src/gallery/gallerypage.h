#ifndef GALLERYPAGE_H
#define GALLERYPAGE_H

#include "basepage.h"

class GalleryModel;
class QLabel;
class QTimer;
class QPushButton;

// =============================================================================
// GalleryPage —— 相册与轮播界面（B 负责）
// 职责：至少 3 张图片、自动/手动切换、离页停止计时。
// 关键验收点：onPageLeave() 必须停止 QTimer，否则离页还在轮播会被扣分。
// 独立测试：tests/harness/gallery_demo.cpp 只装配本页 + GalleryModel。
// =============================================================================

class GalleryPage : public BasePage
{
    Q_OBJECT

public:
    explicit GalleryPage(QWidget *parent = nullptr);
    ~GalleryPage();

    void onPageEnter() override;   // 进入：启动轮播 timer
    void onPageLeave() override;   // 离开：停止轮播 timer（必须）
    void applySettings(const AppSettings &settings) override; // 轮播间隔/模式

private slots:
    void showNext();               // 自动/手动下一张
    void onLoadFailed(const QString &path); // 坏图弹窗提示，不闪退

private:
    GalleryModel *m_model;
    QLabel *m_imageLabel;
    QTimer *m_timer;
    QPushButton *m_prevButton;
    QPushButton *m_nextButton;
};

#endif // GALLERYPAGE_H
