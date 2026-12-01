#ifndef VIDEOPAGE_H
#define VIDEOPAGE_H

#include "basepage.h"

class VideoPlayer;
class QVideoWidget;
class QPushButton;
class QLabel;

class VideoPage : public BasePage
{
    Q_OBJECT
public:
    explicit VideoPage(QWidget *parent = nullptr);
    ~VideoPage();
    void onPageEnter() override;
    void onPageLeave() override;
    void applySettings(const AppSettings &settings) override;

private slots:
    void openVideo();
    void openSample();
    void playSelected();
    void stopVideo();
    void onError(const QString &message);
    void onPlaybackStateChanged(int state);
    void onMediaStatusChanged(int status);

private:
    void ensurePlayer();
    void releasePlayer();
    void selectAndPlay(const QString &path);
    void updateUi();
    void updateTime();
    QVideoWidget *m_videoWidget;
    VideoPlayer *m_player;
    QPushButton *m_openButton;
    QPushButton *m_sampleButton;
    QPushButton *m_playButton;
    QPushButton *m_pauseButton;
    QPushButton *m_stopButton;
    QLabel *m_fileLabel;
    QLabel *m_statusLabel;
    QLabel *m_timeLabel;
    QString m_selectedPath;
    QString m_errorText;
    int m_state;
    int m_volume;
    bool m_active;
    bool m_loading;
    qint64 m_position;
    qint64 m_duration;
};

#endif
