#include <QApplication>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QVideoWidget>
#include <QMediaPlayer>
#include <QDir>
#include <QFileInfo>
#include <QDebug>
#include <QPixmap>
#include <QTouchEvent>

#include "resourcepaths.h"

// =============================================================================
// qt_smoke —— E 的板端冒烟程序（M0 首交付，复核人 C）
// 目的：在 RK3288 实板上验证 Qt 基础能力是否可用，产出可截图的终端输出。
// 验证项：
//   1) Widgets 控件可用（按钮可点击、标签可显示）
//   2) 鼠标事件能通过投屏触发板端 Qt 事件（无物理触摸屏时的生死线验证）
//   3) 触摸事件通路已预留（真触摸屏到手后立即可验）
//   4) 图片解码可用（加载 assets/photos 下的第一张图）
//   5) 视频播放可用（QMediaPlayer 播放 assets/videos 下第一个视频）
//   6) ResourcePaths 资源路径解析在板端真实可用
// 使用：
//   ./qt_smoke                        （默认按环境变量/程序目录定位 assets）
//   ./qt_smoke --assets-dir=/path/to/assets
// 所有输出以 [SMOKE] 为前缀打到 stdout，便于终端截图取证。
// =============================================================================

namespace {

// 在 assets 子目录中找到第一个可用文件（photos: 图片；videos: 视频）
QString firstFileIn(const QString &subDir, const QStringList &nameFilters)
{
    QDir dir(ResourcePaths::assetsRoot() + "/" + subDir);
    if (!dir.exists()) {
        return QString();
    }
    const QFileInfoList list = dir.entryInfoList(nameFilters, QDir::Files, QDir::Name);
    return list.isEmpty() ? QString() : list.first().absoluteFilePath();
}

} // namespace

class SmokeWindow : public QWidget
{
    Q_OBJECT
public:
    SmokeWindow(QWidget *parent = nullptr) : QWidget(parent)
    {
        setWindowTitle(QStringLiteral("Qt Smoke Test (E)"));
        // 关键：接受触摸事件直达控件。没有它，触摸会被 Qt 合成为鼠标事件，
        // 我们就永远收不到 TouchBegin/End，真触摸屏到手时无法验证触摸通路。
        // 注意：这是 QWidget 的属性 WA_*，不是 QApplication 的 AA_*。
        setAttribute(Qt::WA_AcceptTouchEvents, true);
        resize(480, 360);

        auto *layout = new QVBoxLayout(this);

        m_infoLabel = new QLabel(this);
        m_infoLabel->setWordWrap(true);
        m_infoLabel->setText(QStringLiteral("等待操作：点击下方按钮 / 触摸屏幕"));
        layout->addWidget(m_infoLabel);

        m_imageLabel = new QLabel(this);
        m_imageLabel->setMinimumHeight(120);
        m_imageLabel->setAlignment(Qt::AlignCenter);
        layout->addWidget(m_imageLabel);
        loadImage();

        m_videoWidget = new QVideoWidget(this);
        m_videoWidget->setMinimumHeight(120);
        layout->addWidget(m_videoWidget);
        loadVideo();

        auto *button = new QPushButton(QStringLiteral("点击我（鼠标/触摸）"), this);
        layout->addWidget(button);
        connect(button, &QPushButton::clicked, this, [this]() {
            m_clickCount++;
            const QString msg = QStringLiteral("[SMOKE] 按钮点击成功，第 %1 次（鼠标经投屏或真触摸均可触发）")
                                    .arg(m_clickCount);
            qInfo() << msg;
            m_infoLabel->setText(QStringLiteral("按钮已响应 %1 次 ✓").arg(m_clickCount));
        });

        auto *quitButton = new QPushButton(QStringLiteral("退出"), this);
        layout->addWidget(quitButton);
        connect(quitButton, &QPushButton::clicked, this, [this]() {
            qInfo() << "[SMOKE] 正常退出";
            close();
        });
    }

    ~SmokeWindow() override
    {
        if (m_player) {
            m_player->stop();
            delete m_player;
        }
    }

protected:
    // 统一事件入口：既抓触摸事件（为真触摸屏预留），也留鼠标日志
    bool event(QEvent *e) override
    {
        switch (e->type()) {
        case QEvent::TouchBegin:
            qInfo() << "[SMOKE] TouchBegin 触摸按下事件到达";
            return true;
        case QEvent::TouchUpdate:
            return true;
        case QEvent::TouchEnd:
            qInfo() << "[SMOKE] TouchEnd 触摸抬起事件到达";
            return true;
        case QEvent::MouseButtonPress:
            qInfo() << "[SMOKE] MouseButtonPress 鼠标按下（投屏模拟通路验证）";
            break;
        default:
            break;
        }
        return QWidget::event(e);
    }

private:
    void loadImage()
    {
        const QString img = firstFileIn(QStringLiteral("photos"),
                                       {QStringLiteral("*.jpg"), QStringLiteral("*.jpeg"),
                                        QStringLiteral("*.png"), QStringLiteral("*.bmp")});
        if (img.isEmpty()) {
            // 红线验证：资源缺失时给出提示而非闪退
            const QString msg = QStringLiteral("[SMOKE] 图片验证跳过：%1（assets/photos 下无图片，属正常，B 负责放素材）")
                                    .arg(ResourcePaths::lastError().isEmpty()
                                             ? QStringLiteral("未找到 assets/photos")
                                             : ResourcePaths::lastError());
            qWarning() << msg;
            m_imageLabel->setText(QStringLiteral("无图片素材（assets/photos 为空）"));
            return;
        }
        QPixmap pix(img);
        if (pix.isNull()) {
            qWarning() << "[SMOKE] 图片解码失败（文件损坏）：" << img << "——UI 提示而非闪退，符合规范";
            m_imageLabel->setText(QStringLiteral("图片损坏，已提示不闪退"));
            return;
        }
        m_imageLabel->setPixmap(pix.scaled(m_imageLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
        qInfo() << "[SMOKE] 图片加载成功：" << img;
    }

    void loadVideo()
    {
        const QString video = firstFileIn(QStringLiteral("videos"),
                                         {QStringLiteral("*.mp4"), QStringLiteral("*.avi"),
                                          QStringLiteral("*.mkv"), QStringLiteral("*.mov")});
        if (video.isEmpty()) {
            qWarning() << "[SMOKE] 视频验证跳过：assets/videos 下无视频（C 负责放素材）";
            return;
        }
        m_player = new QMediaPlayer(this);
        m_player->setVideoOutput(m_videoWidget);
        // 红线验证：坏视频触发 error 信号时只提示不崩溃
        connect(m_player, QOverload<QMediaPlayer::Error>::of(&QMediaPlayer::error),
                this, [this, video](QMediaPlayer::Error err) {
            qWarning() << "[SMOKE] 播放器错误 code=" << err << "文件：" << video
                       << "——已提示未闪退，符合规范";
        });
        m_player->setMedia(QUrl::fromLocalFile(video));
        m_player->play();
        qInfo() << "[SMOKE] 视频开始播放：" << video;
    }

    QLabel *m_infoLabel = nullptr;
    QLabel *m_imageLabel = nullptr;
    QVideoWidget *m_videoWidget = nullptr;
    QMediaPlayer *m_player = nullptr;
    int m_clickCount = 0;
};

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    qInfo() << "[SMOKE] ===== Qt 冒烟测试开始 =====";
    qInfo() << "[SMOKE] Qt 版本：" << QT_VERSION_STR << "运行时：" << qVersion();
    qInfo() << "[SMOKE] 启动参数：" << app.arguments().join(' ');

    ResourcePaths::initialize(app.arguments());
    qInfo() << "[SMOKE] 资源根目录：" << ResourcePaths::assetsRoot();

    SmokeWindow window;
    window.show();

    const int ret = app.exec();
    qInfo() << "[SMOKE] ===== Qt 冒烟测试结束，退出码" << ret << "=====";
    return ret;
}

#include "main.moc"
