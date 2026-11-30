#include "videoplayer.h"

#include <QDebug>
#include <QFile>
#include <QFileInfo>
#include <QMediaContent>
#include <QMediaPlayer>
#include <QTimer>
#include <QUrl>
#include <QVideoWidget>

VideoPlayer::VideoPlayer(QWidget *videoOutput, QObject *parent)
    : QObject(parent), m_output(qobject_cast<QVideoWidget *>(videoOutput)),
      m_player(nullptr), m_volume(70), m_generation(0), m_errorReported(false)
{
}

VideoPlayer::~VideoPlayer()
{
    destroyBackend();
}

void VideoPlayer::destroyBackend()
{
    ++m_generation; // 使上一轮加载的异步回调失效。
    if (!m_player)
        return;
    QMediaPlayer *old = m_player;
    m_player = nullptr;
    disconnect(old, nullptr, this, nullptr);
    old->stop();
    old->setMedia(QMediaContent());
    old->setVideoOutput(static_cast<QVideoWidget *>(nullptr));
    delete old;
    qInfo() << "[C][VideoPlayer] backend destroyed; media unloaded; output detached";
}

void VideoPlayer::reportError(const QString &message)
{
    if (m_errorReported)
        return;
    m_errorReported = true;
    qWarning().noquote() << "[C][VideoPlayer]" << message;
    emit errorOccurred(message);
    const quint64 generation = m_generation;
    // 不在媒体后端发信号的调用栈中销毁该后端。
    QTimer::singleShot(0, this, [this, generation]() {
        if (generation != m_generation)
            return;
        destroyBackend();
        emit playbackStateChanged(int(QMediaPlayer::StoppedState));
        emit mediaStatusChanged(int(QMediaPlayer::NoMedia));
        emit positionChanged(0);
        emit durationChanged(0);
    });
}

bool VideoPlayer::playFile(const QString &absolutePath)
{
    destroyBackend();
    m_errorReported = false;
    emit playbackStateChanged(int(QMediaPlayer::StoppedState));
    emit positionChanged(0);
    emit durationChanged(0);
    const QFileInfo info(absolutePath);
    if (absolutePath.isEmpty() || !info.exists() || !info.isFile()) {
        reportError(QStringLiteral("视频文件不存在或不是普通文件：%1").arg(absolutePath));
        return false;
    }
    QFile probe(info.absoluteFilePath());
    if (!probe.open(QIODevice::ReadOnly)) {
        reportError(QStringLiteral("无法读取视频：%1\n%2")
                    .arg(info.fileName(), probe.errorString()));
        return false;
    }
    if (probe.size() == 0) {
        reportError(QStringLiteral("视频文件为空：%1").arg(info.fileName()));
        return false;
    }
    probe.close();
    if (!m_output) {
        reportError(QStringLiteral("视频输出控件不可用，请重新进入视频页。"));
        return false;
    }

    QMediaPlayer *backend = new QMediaPlayer(this);
    m_player = backend;
    const quint64 generation = m_generation;
    connect(backend, &QMediaPlayer::stateChanged, this,
            [this, generation](QMediaPlayer::State state) {
        if (generation != m_generation) return;
        qInfo() << "[C][VideoPlayer] state" << int(state);
        emit playbackStateChanged(int(state));
    });
    connect(backend, &QMediaPlayer::mediaStatusChanged, this,
            [this, backend, generation](QMediaPlayer::MediaStatus status) {
        if (generation != m_generation) return;
        qInfo() << "[C][VideoPlayer] media status" << int(status);
        emit mediaStatusChanged(int(status));
        if (status == QMediaPlayer::InvalidMedia) {
            const QString detail = backend->errorString();
            reportError(detail.isEmpty() ? QStringLiteral("视频损坏或当前系统不支持其格式。") : detail);
        }
    });
    connect(backend, static_cast<void (QMediaPlayer::*)(QMediaPlayer::Error)>(&QMediaPlayer::error),
            this, [this, backend, generation](QMediaPlayer::Error error) {
        if (generation != m_generation || error == QMediaPlayer::NoError) return;
        qWarning() << "[C][VideoPlayer] backend error" << int(error) << backend->errorString();
        const QString detail = backend->errorString();
        reportError(detail.isEmpty() ? QStringLiteral("播放失败，请检查视频格式和媒体后端。") : detail);
    });
    connect(backend, &QMediaPlayer::positionChanged, this, [this, generation](qint64 value) {
        if (generation == m_generation) emit positionChanged(value);
    });
    connect(backend, &QMediaPlayer::durationChanged, this, [this, generation](qint64 value) {
        if (generation == m_generation) emit durationChanged(value);
    });
    backend->setVideoOutput(m_output.data());
    backend->setVolume(m_volume);
    if (!backend->isAvailable()) {
        reportError(QStringLiteral("当前系统没有可用的 Qt 媒体播放服务。请保留日志检查后端。"));
        return false;
    }
    qInfo().noquote() << "[C][VideoPlayer] load" << info.absoluteFilePath();
    backend->setMedia(QMediaContent(QUrl::fromLocalFile(info.absoluteFilePath())));
    if (m_errorReported) return false;
    backend->play();
    return !m_errorReported;
}

void VideoPlayer::resume()
{
    if (m_player && !m_errorReported && m_player->state() == QMediaPlayer::PausedState)
        m_player->play();
}

void VideoPlayer::pause()
{
    if (m_player && !m_errorReported && m_player->state() == QMediaPlayer::PlayingState)
        m_player->pause();
}

void VideoPlayer::stop()
{
    destroyBackend();
    emit playbackStateChanged(int(QMediaPlayer::StoppedState));
    emit mediaStatusChanged(int(QMediaPlayer::NoMedia));
    emit positionChanged(0);
    emit durationChanged(0);
}

void VideoPlayer::setVolume(int value)
{
    m_volume = qBound(0, value, 100);
    if (m_player) m_player->setVolume(m_volume);
}
