#include "videopage.h"

#include "resourcepaths.h"
#include "videoplayer.h"

#include <QDebug>
#include <QDir>
#include <QFileDialog>
#include <QFileInfo>
#include <QHBoxLayout>
#include <QLabel>
#include <QList>
#include <QMediaPlayer>
#include <QPushButton>
#include <QVBoxLayout>
#include <QVideoWidget>

namespace {
QString timeText(qint64 milliseconds)
{
    const qint64 seconds = qMax<qint64>(0, milliseconds) / 1000;
    return QStringLiteral("%1:%2").arg(seconds / 60, 2, 10, QLatin1Char('0'))
                                 .arg(seconds % 60, 2, 10, QLatin1Char('0'));
}
}

VideoPage::VideoPage(QWidget *parent)
    : BasePage(parent), m_videoWidget(new QVideoWidget(this)), m_player(nullptr),
      m_openButton(new QPushButton(QStringLiteral("选择视频"), this)),
      m_sampleButton(new QPushButton(QStringLiteral("示例视频"), this)),
      m_playButton(new QPushButton(QStringLiteral("播放"), this)),
      m_pauseButton(new QPushButton(QStringLiteral("暂停"), this)),
      m_stopButton(new QPushButton(QStringLiteral("停止"), this)),
      m_fileLabel(new QLabel(QStringLiteral("未选择视频"), this)),
      m_statusLabel(new QLabel(this)), m_timeLabel(new QLabel(this)),
      m_state(int(QMediaPlayer::StoppedState)), m_volume(AppSettings::defaults().volume),
      m_active(true), m_loading(false), m_position(0), m_duration(0)
{
    auto *back = new QPushButton(QStringLiteral("返回"), this);
    const QList<QPushButton *> buttons = {m_openButton, m_sampleButton, m_playButton,
                                         m_pauseButton, m_stopButton, back};
    for (QPushButton *button : buttons) button->setMinimumHeight(44);
    m_fileLabel->setWordWrap(true);
    m_fileLabel->setTextFormat(Qt::PlainText);
    m_statusLabel->setWordWrap(true);
    m_statusLabel->setTextFormat(Qt::PlainText);
    m_videoWidget->setMinimumSize(240, 140);

    auto *files = new QHBoxLayout();
    files->addWidget(m_openButton); files->addWidget(m_sampleButton); files->addWidget(back);
    auto *controls = new QHBoxLayout();
    controls->addWidget(m_playButton); controls->addWidget(m_pauseButton); controls->addWidget(m_stopButton);
    auto *layout = new QVBoxLayout(this);
    layout->addLayout(files); layout->addWidget(m_fileLabel);
    layout->addWidget(m_videoWidget, 1); layout->addWidget(m_statusLabel);
    layout->addWidget(m_timeLabel); layout->addLayout(controls);

    connect(m_openButton, &QPushButton::clicked, this, &VideoPage::openVideo);
    connect(m_sampleButton, &QPushButton::clicked, this, &VideoPage::openSample);
    connect(m_playButton, &QPushButton::clicked, this, &VideoPage::playSelected);
    connect(m_pauseButton, &QPushButton::clicked, this, [this]() {
        if (m_player) m_player->pause();
    });
    connect(m_stopButton, &QPushButton::clicked, this, &VideoPage::stopVideo);
    connect(back, &QPushButton::clicked, this, [this]() { emit navigationRequested(PageId::Home); });
    updateUi(); updateTime();
}

VideoPage::~VideoPage()
{
    releasePlayer();
}

void VideoPage::ensurePlayer()
{
    if (m_player) return;
    m_player = new VideoPlayer(m_videoWidget, this);
    m_player->setVolume(m_volume);
    connect(m_player, &VideoPlayer::errorOccurred, this, &VideoPage::onError);
    connect(m_player, &VideoPlayer::playbackStateChanged, this, &VideoPage::onPlaybackStateChanged);
    connect(m_player, &VideoPlayer::mediaStatusChanged, this, &VideoPage::onMediaStatusChanged);
    connect(m_player, &VideoPlayer::positionChanged, this, [this](qint64 value) {
        m_position = value; updateTime();
    });
    connect(m_player, &VideoPlayer::durationChanged, this, [this](qint64 value) {
        m_duration = value; updateTime();
    });
}

void VideoPage::releasePlayer()
{
    if (!m_player) return;
    disconnect(m_player, nullptr, this, nullptr);
    delete m_player; // 析构中停止、卸载媒体、断开输出并销毁实际后端。
    m_player = nullptr;
    qInfo() << "[C][VideoPage] player released";
}

void VideoPage::onPageEnter()
{
    m_active = true;
    m_errorText.clear(); m_loading = false;
    m_state = int(QMediaPlayer::StoppedState);
    ensurePlayer();
    qInfo() << "[C][VideoPage] onPageEnter; ready, no automatic playback";
    updateUi();
}

void VideoPage::onPageLeave()
{
    m_active = false;
    releasePlayer();
    m_state = int(QMediaPlayer::StoppedState);
    m_loading = false; m_position = 0; m_duration = 0;
    qInfo() << "[C][VideoPage] onPageLeave complete; active player is null";
    updateUi(); updateTime();
}

void VideoPage::applySettings(const AppSettings &settings)
{
    m_volume = qBound(0, settings.volume, 100);
    if (m_player) m_player->setVolume(m_volume);
    qInfo() << "[C][VideoPage] volume" << m_volume;
}

void VideoPage::openVideo()
{
    const QString directory = m_selectedPath.isEmpty() ? ResourcePaths::assetsRoot()
                                                      : QFileInfo(m_selectedPath).absolutePath();
    const QString path = QFileDialog::getOpenFileName(this, QStringLiteral("选择本地视频"), directory,
        QStringLiteral("视频文件 (*.mp4 *.mkv *.avi *.mov *.webm *.mpeg *.mpg);;所有文件 (*)"));
    if (!path.isEmpty()) selectAndPlay(path);
}

void VideoPage::openSample()
{
    const QString path = ResourcePaths::assetFilePath(QStringLiteral("videos/demo.mp4"));
    if (path.isEmpty()) {
        stopVideo();
        onError(ResourcePaths::lastError());
        return;
    }
    selectAndPlay(path);
}

void VideoPage::selectAndPlay(const QString &path)
{
    // 切换文件必须结束旧媒体；否则暂停状态下会误将旧视频继续播放。
    if (m_player) m_player->stop();
    m_selectedPath = QFileInfo(path).absoluteFilePath();
    m_fileLabel->setText(m_selectedPath);
    playSelected();
}

void VideoPage::playSelected()
{
    if (!m_active || m_selectedPath.isEmpty()) return;
    ensurePlayer();
    if (m_state == int(QMediaPlayer::PausedState) && m_errorText.isEmpty()) {
        m_player->resume();
        return;
    }
    m_errorText.clear(); m_loading = true; m_position = 0; m_duration = 0;
    updateUi(); updateTime();
    // 返回 true 不是解码成功证明；实际状态、错误继续由信号驱动。
    if (!m_player->playFile(m_selectedPath)) m_loading = false;
    updateUi();
}

void VideoPage::stopVideo()
{
    if (m_player) m_player->stop();
    m_loading = false;
    updateUi();
}

void VideoPage::onError(const QString &message)
{
    m_errorText = message;
    m_loading = false;
    qWarning().noquote() << "[C][VideoPage]" << message;
    updateUi(); // 非模态的可见提示，仍可选择正常文件恢复。
}

void VideoPage::onPlaybackStateChanged(int state)
{
    m_state = state;
    updateUi();
}

void VideoPage::onMediaStatusChanged(int status)
{
    m_loading = status == int(QMediaPlayer::LoadingMedia)
             || status == int(QMediaPlayer::BufferingMedia)
             || status == int(QMediaPlayer::StalledMedia);
    updateUi();
}

void VideoPage::updateUi()
{
    const bool playing = m_state == int(QMediaPlayer::PlayingState);
    const bool paused = m_state == int(QMediaPlayer::PausedState);
    m_openButton->setEnabled(m_active); m_sampleButton->setEnabled(m_active);
    m_playButton->setEnabled(m_active && !m_selectedPath.isEmpty() && (!playing || !m_errorText.isEmpty()));
    m_playButton->setText(paused && m_errorText.isEmpty() ? QStringLiteral("继续播放") : QStringLiteral("播放"));
    m_pauseButton->setEnabled(m_active && playing && m_errorText.isEmpty());
    m_stopButton->setEnabled(m_active && m_player && (playing || paused || m_loading));
    if (!m_active) m_statusLabel->setText(QStringLiteral("已离开视频页"));
    else if (!m_errorText.isEmpty()) m_statusLabel->setText(QStringLiteral("播放错误：%1\n可重新选择视频或重试。").arg(m_errorText));
    else if (paused) m_statusLabel->setText(QStringLiteral("状态：已暂停"));
    else if (m_loading) m_statusLabel->setText(QStringLiteral("状态：正在加载/缓冲"));
    else if (playing) m_statusLabel->setText(QStringLiteral("状态：播放中"));
    else m_statusLabel->setText(m_selectedPath.isEmpty() ? QStringLiteral("状态：请选择视频") : QStringLiteral("状态：已停止"));
}

void VideoPage::updateTime()
{
    m_timeLabel->setText(timeText(m_position) + QStringLiteral(" / ") + timeText(m_duration));
}
