#include "videoplayer.h"

#include <QMediaPlayer>
#include <QVideoWidget>
#include <QFileInfo>
#include <QWidget>

VideoPlayer::VideoPlayer(QWidget *videoOutput, QObject *parent)
    : QObject(parent)
    , m_player(nullptr)
{
    // TODO(C): m_player = new QMediaPlayer(this);
    //          m_player->setVideoOutput(qobject_cast<QVideoWidget*>(videoOutput));
    //          connect(m_player, &QMediaPlayer::error, ... emit errorOccurred);
    Q_UNUSED(videoOutput);
}

VideoPlayer::~VideoPlayer()
{
}

bool VideoPlayer::playFile(const QString &absolutePath)
{
    // TODO(C): 判空 + QFileInfo::exists()，坏视频发 errorOccurred 并返回 false；
    //          正常视频 setMedia(QUrl::fromLocalFile(path)) 后 play()。
    if (absolutePath.isEmpty() || !QFileInfo::exists(absolutePath)) {
        emit errorOccurred(QStringLiteral("视频文件不存在: ") + absolutePath);
        return false;
    }
    return true;
}

void VideoPlayer::pause()
{
    // TODO(C): m_player->pause();
}

void VideoPlayer::stop()
{
    // TODO(C): m_player->stop();
}

void VideoPlayer::setVolume(int value)
{
    // TODO(C): m_player->setVolume(qBound(0, value, 100));
    Q_UNUSED(value);
}
