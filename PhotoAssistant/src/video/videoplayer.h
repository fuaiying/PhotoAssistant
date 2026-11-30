#ifndef VIDEOPLAYER_H
#define VIDEOPLAYER_H

#include <QObject>
#include <QPointer>
#include <QString>

class QMediaPlayer;
class QVideoWidget;
class QWidget;

// C 的媒体后端。播放器按每次加载创建，停止/销毁时卸载媒体并断开输出。
class VideoPlayer : public QObject
{
    Q_OBJECT
public:
    explicit VideoPlayer(QWidget *videoOutput, QObject *parent = nullptr);
    ~VideoPlayer();

    // true 仅表示请求被接受；实际解码错误由异步 errorOccurred 报告。
    bool playFile(const QString &absolutePath);
    void resume();
    void pause();
    void stop();
    void setVolume(int value);

signals:
    void errorOccurred(const QString &message);
    void playbackStateChanged(int state);
    void mediaStatusChanged(int status);
    void positionChanged(qint64 position);
    void durationChanged(qint64 duration);

private:
    void destroyBackend();
    void reportError(const QString &message);
    QPointer<QVideoWidget> m_output;
    QMediaPlayer *m_player;
    int m_volume;
    quint64 m_generation;
    bool m_errorReported;
};

#endif
