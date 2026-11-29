#ifndef VIDEOPLAYER_H
#define VIDEOPLAYER_H

#include <QObject>

class QMediaPlayer;
class QVideoWidget;
class QWidget;
class QString;

// =============================================================================
// VideoPlayer —— Qt5 媒体后端封装（C 负责）
// 职责：QMediaPlayer/QVideoWidget 资源由本类持有，对外暴露播放/暂停/停止。
// 边界：只服务视频页，不操作其他模块；坏视频报错后仍能播放正常视频（验收点）。
// 调用方式：VideoPage 持有一个 VideoPlayer，把 QVideoWidget 嵌入自己的布局。
// 依赖：Qt5 multimedia + multimediawidgets（见 video.pri）。
// =============================================================================

class VideoPlayer : public QObject
{
    Q_OBJECT

public:
    explicit VideoPlayer(QWidget *videoOutput, QObject *parent = nullptr);
    ~VideoPlayer();

    // 加载并播放本地文件；文件不存在/损坏返回 false 并发 errorOccurred
    bool playFile(const QString &absolutePath);
    void pause();
    void stop();
    void setVolume(int value);   // 0..100

signals:
    void errorOccurred(const QString &message);   // 坏视频提示，UI 弹窗不闪退
    void playbackStateChanged(int state);

private:
    QMediaPlayer *m_player;
};

#endif // VIDEOPLAYER_H
