#include "gallerypage.h"

#include "gallerymodel.h"
#include "resourcepaths.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QTimer>
#include <QPushButton>
#include <QPixmap>
#include <QMessageBox>

GalleryPage::GalleryPage(QWidget *parent)
    : BasePage(parent)
    , m_model(new GalleryModel(this))
    , m_imageLabel(new QLabel(this))
    , m_timer(new QTimer(this))
    , m_prevButton(new QPushButton(QStringLiteral("上一张"), this))
    , m_nextButton(new QPushButton(QStringLiteral("下一张"), this))
{
    m_imageLabel->setAlignment(Qt::AlignCenter);
    m_imageLabel->setMinimumSize(480, 320);

    auto *ctrl = new QHBoxLayout();
    ctrl->addWidget(m_prevButton);
    ctrl->addWidget(m_nextButton);

    auto *layout = new QVBoxLayout(this);
    layout->addWidget(m_imageLabel);
    layout->addLayout(ctrl);

    m_timer->setInterval(AppSettings::defaults().slideIntervalMs);
    connect(m_timer, &QTimer::timeout, this, &GalleryPage::showNext);
    connect(m_prevButton, &QPushButton::clicked, m_model, &GalleryModel::previous);
    connect(m_nextButton, &QPushButton::clicked, m_model, &GalleryModel::next);
    connect(m_model, &GalleryModel::currentIndexChanged,
            this, [this](int) { showNext(); });
    connect(m_model, &GalleryModel::loadFailed,
            this, &GalleryPage::onLoadFailed);

    // TODO(B): 启动时用 ResourcePaths::assetFilePath("photos") 作为目录；
    //          本骨架先不自动 refresh，运行时加载，避免无素材时崩溃。
}

GalleryPage::~GalleryPage()
{
}

void GalleryPage::onPageEnter()
{
    // TODO(B): m_model->refresh(ResourcePaths::assetFilePath("photos")) 后可启动：
    //          if (AppSettings::defaults().autoPlay) m_timer->start();
}

void GalleryPage::onPageLeave()
{
    m_timer->stop();   // 离页必停，验收点
}

void GalleryPage::applySettings(const AppSettings &settings)
{
    m_timer->setInterval(settings.slideIntervalMs);
    if (!settings.autoPlay) {
        m_timer->stop();
    }
}

void GalleryPage::showNext()
{
    const QString path = m_model->currentImagePath();
    if (path.isEmpty()) {
        return;
    }
    QPixmap pix(path);
    if (pix.isNull()) {
        onLoadFailed(path);
        return;
    }
    m_imageLabel->setPixmap(pix.scaled(m_imageLabel->size(),
                                       Qt::KeepAspectRatio,
                                       Qt::SmoothTransformation));
}

void GalleryPage::onLoadFailed(const QString &path)
{
    // 坏图：弹窗提示；Demo 里也可改为 qWarning，绝不因坏图崩溃。
    QMessageBox::warning(this, QStringLiteral("图片加载失败"),
                         QStringLiteral("无法加载图片：%1").arg(path));
}
