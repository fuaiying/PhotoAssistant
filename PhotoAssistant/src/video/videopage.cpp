#include "videopage.h"

#include "videoplayer.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QVideoWidget>
#include <QMessageBox>

VideoPage::VideoPage(QWidget *parent)
    : BasePage(parent)
    , m_videoWidget(new QVideoWidget(this))
    , m_player(new VideoPlayer(m_videoWidget, this))
    , m_playButton(new QPushButton(QStringLiteral("播放"), this))
    , m_stopButton(new QPushButton(QStringLiteral("停止"), this))
{
    auto *ctrl = new QHBoxLayout();
    ctrl->addWidget(m_playButton);
    ctrl->addWidget(m_stopButton);

    auto *layout = new QVBoxLayout(this);
    layout->addWidget(m_videoWidget);
    layout->addLayout(ctrl);

    connect(m_playButton, &QPushButton::clicked, this, &VideoPage::openVideo);
    connect(m_stopButton, &QPushButton::clicked, m_player, &VideoPlayer::stop);
    connect(m_player, &VideoPlayer::errorOccurred, this, &VideoPage::onError);
}

VideoPage::~VideoPage()
{
}

void VideoPage::onPageEnter()
{
    // TODO(C): 恢复播放状态（如需）
}

void VideoPage::onPageLeave()
{
    m_player->stop();   // 离页必须停止
}

void VideoPage::applySettings(const AppSettings &settings)
{
    m_player->setVolume(settings.volume);
}

void VideoPage::openVideo()
{
    // TODO(C): QFileDialog 选文件 → m_player->playFile(path)；
    //          板端可直接用 ResourcePaths::assetFilePath("videos/demo.mp4")。
    //          这里只留空实现骨架，避免 Demo 依赖文件对话框。
}

void VideoPage::onError(const QString &message)
{
    QMessageBox::warning(this, QStringLiteral("视频播放错误"), message);
}
