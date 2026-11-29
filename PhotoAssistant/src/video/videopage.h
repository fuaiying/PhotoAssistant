#ifndef VIDEOPAGE_H
#define VIDEOPAGE_H

#include "basepage.h"

class VideoPlayer;
class QVideoWidget;
class QPushButton;

// =============================================================================
// VideoPage —— 视频播放与触摸控制页（C 负责）
// 职责：板端播放、暂停/停止、返回；坏视频提示后可恢复播放正常视频。
// 关键验收点：onPageLeave() 必须停止播放，离页不留后台音频。
// 独立测试：tests/harness/video_demo.cpp 只装配本页 + VideoPlayer。
// =============================================================================

class VideoPage : public BasePage
{
    Q_OBJECT

public:
    explicit VideoPage(QWidget *parent = nullptr);
    ~VideoPage();

    void onPageEnter() override;
    void onPageLeave() override;   // 离开：stop()
    void applySettings(const AppSettings &settings) override; // 音量

private slots:
    void openVideo();              // TODO(C): QFileDialog 选视频后 playFile
    void onError(const QString &message); // 坏视频弹窗

private:
    QVideoWidget *m_videoWidget;
    VideoPlayer *m_player;
    QPushButton *m_playButton;
    QPushButton *m_stopButton;
};

#endif // VIDEOPAGE_H
