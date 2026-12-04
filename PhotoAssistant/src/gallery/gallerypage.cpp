#include "gallerypage.h"

#include "gallerymodel.h"
#include "fullscreenview.h"
#include "resourcepaths.h"

#include <QCoreApplication>
#include <QDir>
#include <QFileDialog>
#include <QFileInfo>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QImage>
#include <QImageReader>
#include <QLabel>
#include <QMessageBox>
#include <QPixmap>
#include <QPushButton>
#include <QRadioButton>
#include <QResizeEvent>
#include <QSpinBox>
#include <QTimer>

GalleryPage::GalleryPage(QWidget *parent)
    : BasePage(parent)
    , m_model(new GalleryModel(this))
    , m_fullView(0)
    , m_imageLabel(new QLabel(this))
    , m_statusLabel(new QLabel(this))
    , m_timer(new QTimer(this))
    , m_prevButton(new QPushButton(QStringLiteral("上一张"), this))
    , m_nextButton(new QPushButton(QStringLiteral("下一张"), this))
    , m_playButton(new QPushButton(QStringLiteral("自动轮播：关"), this))
    , m_uploadButton(new QPushButton(QStringLiteral("上传图片"), this))
    , m_deleteButton(new QPushButton(QStringLiteral("删除当前图片"), this))
    , m_fullButton(new QPushButton(QStringLiteral("全屏显示"), this))
    , m_reloadButton(new QPushButton(QStringLiteral("重新加载"), this))
    , m_radio5s(new QRadioButton(QStringLiteral("5 秒"), this))
    , m_radio10s(new QRadioButton(QStringLiteral("10 秒"), this))
    , m_radioCustom(new QRadioButton(QStringLiteral("自定义"), this))
    , m_customSpin(new QSpinBox(this))
    , m_intervalSec(AppSettings::defaults().slideIntervalMs / 1000)
    , m_autoPlay(false)
{
    m_imageLabel->setAlignment(Qt::AlignCenter);
    m_imageLabel->setMinimumSize(480, 320);
    m_imageLabel->setStyleSheet(QStringLiteral(
        "QLabel { background: #f0f0f0; border: 1px solid #cccccc; }"));
    m_imageLabel->setText(QStringLiteral("尚未加载图片"));

    m_statusLabel->setAlignment(Qt::AlignCenter);

    // ---- 按钮行 ----
    QHBoxLayout *btnRow = new QHBoxLayout();
    btnRow->addStretch();
    btnRow->addWidget(m_prevButton);
    btnRow->addWidget(m_nextButton);
    btnRow->addWidget(m_playButton);
    btnRow->addWidget(m_uploadButton);
    btnRow->addWidget(m_deleteButton);
    btnRow->addWidget(m_fullButton);
    btnRow->addWidget(m_reloadButton);
    btnRow->addStretch();

    // ---- 轮播间隔 ----
    m_radio5s->setChecked(m_intervalSec == 5);
    m_radio10s->setChecked(m_intervalSec == 10);
    m_radioCustom->setChecked(m_intervalSec != 5 && m_intervalSec != 10);
    m_customSpin->setRange(1, 60);
    m_customSpin->setValue(m_intervalSec);
    m_customSpin->setSuffix(QStringLiteral(" 秒"));
    m_customSpin->setEnabled(m_radioCustom->isChecked());

    QHBoxLayout *intervalRow = new QHBoxLayout();
    intervalRow->addWidget(m_radio5s);
    intervalRow->addWidget(m_radio10s);
    intervalRow->addWidget(m_radioCustom);
    intervalRow->addWidget(m_customSpin);
    intervalRow->addStretch();

    QGroupBox *intervalBox = new QGroupBox(QStringLiteral("轮播间隔"), this);
    intervalBox->setLayout(intervalRow);

    QVBoxLayout *root = new QVBoxLayout(this);
    root->addWidget(m_imageLabel, 1);
    root->addWidget(m_statusLabel);
    root->addWidget(intervalBox);
    root->addLayout(btnRow);

    m_timer->setInterval(m_intervalSec * 1000);

    connect(m_timer, &QTimer::timeout, m_model, &GalleryModel::next);
    connect(m_prevButton, &QPushButton::clicked, m_model, &GalleryModel::previous);
    connect(m_nextButton, &QPushButton::clicked, m_model, &GalleryModel::next);
    connect(m_playButton, &QPushButton::clicked, this, &GalleryPage::toggleAutoPlay);
    connect(m_uploadButton, &QPushButton::clicked, this, &GalleryPage::uploadImages);
    connect(m_deleteButton, &QPushButton::clicked, this, &GalleryPage::deleteCurrentImage);
    connect(m_fullButton, &QPushButton::clicked, this, &GalleryPage::showFullScreen);
    connect(m_reloadButton, &QPushButton::clicked, this, &GalleryPage::reloadImages);
    connect(m_radio5s, &QRadioButton::clicked, this, &GalleryPage::applyInterval);
    connect(m_radio10s, &QRadioButton::clicked, this, &GalleryPage::applyInterval);
    connect(m_radioCustom, &QRadioButton::clicked, this, &GalleryPage::applyInterval);
    connect(m_customSpin, SIGNAL(valueChanged(int)), this, SLOT(applyInterval()));
    connect(m_model, &GalleryModel::currentIndexChanged, this, &GalleryPage::showNext);
    connect(m_model, &GalleryModel::loadFailed, this, &GalleryPage::onLoadFailed);

    refreshImages();
}

GalleryPage::~GalleryPage()
{
}

QString GalleryPage::photosDir() const
{
    QString root = ResourcePaths::assetsRoot();
    if (root.isEmpty()) {
        root = QDir(QCoreApplication::applicationDirPath()).filePath(QStringLiteral("assets"));
    }
    return QDir(root).filePath(QStringLiteral("photos"));
}

void GalleryPage::refreshImages()
{
    const bool ok = m_model->refresh(photosDir());
    if (!ok) {
        m_imageLabel->setText(QStringLiteral("未找到图片，请点击“上传图片”添加"));
        m_statusLabel->setText(QStringLiteral("0 / 0    轮播间隔：%1 秒").arg(m_intervalSec));
        return;
    }
    showNext();
}

void GalleryPage::updateStatusText()
{
    const QString name = QFileInfo(m_model->currentImagePath()).fileName();
    m_statusLabel->setText(QStringLiteral("%1 / %2  -  %3    轮播间隔：%4 秒")
                           .arg(m_model->currentIndex() + 1)
                           .arg(m_model->count())
                           .arg(name)
                           .arg(m_intervalSec));
}

void GalleryPage::onPageEnter()
{
    refreshImages();
    if (m_autoPlay && m_model->count() > 0 && !m_timer->isActive()) {
        m_timer->start();
    }
}

void GalleryPage::onPageLeave()
{
    m_timer->stop();   // 离页必停，验收点
}

void GalleryPage::applySettings(const AppSettings &settings)
{
    m_autoPlay = settings.autoPlay;
    m_playButton->setText(m_autoPlay ? QStringLiteral("自动轮播：开")
                                     : QStringLiteral("自动轮播：关"));

    const int sec = qBound(1, settings.slideIntervalMs / 1000, 60);
    m_intervalSec = sec;
    m_timer->setInterval(sec * 1000);
    if (sec == 5) {
        m_radio5s->setChecked(true);
    } else if (sec == 10) {
        m_radio10s->setChecked(true);
    } else {
        m_radioCustom->setChecked(true);
    }
    m_customSpin->setValue(sec);
    m_customSpin->setEnabled(m_radioCustom->isChecked());

    if (!settings.autoPlay) {
        m_timer->stop();
    } else if (m_model->count() > 0) {
        m_timer->start();
    }
    updateStatusText();
}

void GalleryPage::toggleAutoPlay()
{
    m_autoPlay = !m_autoPlay;
    m_playButton->setText(m_autoPlay ? QStringLiteral("自动轮播：开")
                                     : QStringLiteral("自动轮播：关"));
    if (!m_autoPlay) {
        m_timer->stop();
    } else if (m_model->count() > 0) {
        m_timer->start();
    }
}

void GalleryPage::applyInterval()
{
    int sec = 5;
    if (m_radio10s->isChecked()) {
        sec = 10;
    } else if (m_radioCustom->isChecked()) {
        sec = m_customSpin->value();
    }
    m_intervalSec = sec;
    m_customSpin->setEnabled(m_radioCustom->isChecked());
    m_timer->setInterval(sec * 1000);
    if (m_timer->isActive()) {
        m_timer->start();   // 立刻按新间隔重新计时
    }
    updateStatusText();
}

void GalleryPage::showNext()
{
    const QString path = m_model->currentImagePath();
    if (path.isEmpty()) {
        m_imageLabel->setText(QStringLiteral("尚未加载图片"));
        updateStatusText();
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
    updateStatusText();
}

void GalleryPage::onLoadFailed(const QString &path)
{
    QMessageBox::warning(this, QStringLiteral("图片读取失败"),
                         QStringLiteral("无法读取图片：%1\n文件可能已损坏或格式不支持，已跳过该图片。")
                             .arg(QFileInfo(path).fileName()));
}

void GalleryPage::uploadImages()
{
    const QStringList files = QFileDialog::getOpenFileNames(
        this,
        QStringLiteral("选择要上传的图片（可多选）"),
        QDir::homePath(),
        QStringLiteral("图片文件 (*.png *.jpg *.jpeg *.bmp *.gif *.PNG *.JPG *.JPEG *.BMP *.GIF)"));
    if (files.isEmpty()) {
        return;
    }

    static const QStringList allowed = QStringList()
        << QStringLiteral("png") << QStringLiteral("jpg") << QStringLiteral("jpeg")
        << QStringLiteral("bmp") << QStringLiteral("gif");

    int added = 0;
    QStringList failed;
    QString firstAdded;
    Q_FOREACH (const QString &file, files) {
        const QFileInfo fi(file);
        if (!allowed.contains(fi.suffix().toLower())) {
            failed << fi.fileName() + QStringLiteral("（格式不支持）");
            continue;
        }
        // 上传时自动识别坏图：真解码一次，失败则弹窗并拒收。
        QImageReader probe(file);
        const QImage image = probe.canRead() ? probe.read() : QImage();
        if (image.isNull()) {
            QMessageBox::warning(this, QStringLiteral("图片读取失败"),
                                 QStringLiteral("无法读取图片：%1\n文件可能已损坏或格式不支持，已跳过该图片。")
                                     .arg(fi.fileName()));
            failed << fi.fileName() + QStringLiteral("（损坏图片）");
            continue;
        }
        QString newPath;
        QString error;
        if (!m_model->addImage(file, &newPath, &error)) {
            failed << fi.fileName() + QStringLiteral("（") + error + QStringLiteral("）");
            continue;
        }
        ++added;
        if (firstAdded.isEmpty()) {
            firstAdded = newPath;
        }
    }

    refreshImages();
    if (!firstAdded.isEmpty()) {
        const QString targetName = QFileInfo(firstAdded).fileName();
        for (int i = 0; i < m_model->count(); ++i) {
            if (QFileInfo(m_model->imagePathAt(i)).fileName() == targetName) {
                m_model->setCurrentIndex(i);
                break;
            }
        }
        showNext();
    }

    if (!failed.isEmpty()) {
        QMessageBox::warning(this, QStringLiteral("上传完成（部分失败）"),
                             QStringLiteral("成功加入 %1 张。\n\n以下文件未成功加入：\n%2")
                                 .arg(added).arg(failed.join(QStringLiteral("\n"))));
    } else {
        QMessageBox::information(this, QStringLiteral("上传成功"),
                                 QStringLiteral("已加入 %1 张图片。").arg(added));
    }
}

void GalleryPage::deleteCurrentImage()
{
    const QString path = m_model->currentImagePath();
    if (path.isEmpty()) {
        QMessageBox::information(this, QStringLiteral("删除图片"),
                                 QStringLiteral("当前没有图片可删除。"));
        return;
    }
    const QString name = QFileInfo(path).fileName();
    const QMessageBox::StandardButton answer = QMessageBox::question(
        this, QStringLiteral("删除图片"),
        QStringLiteral("确定要删除「%1」吗？此操作不可撤销。").arg(name),
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    if (answer != QMessageBox::Yes) {
        return;
    }
    QString error;
    if (!m_model->removeCurrent(0, &error)) {
        QMessageBox::warning(this, QStringLiteral("删除失败"), error);
        return;
    }
    refreshImages();
}

void GalleryPage::showFullScreen()
{
    if (!m_fullView) {
        m_fullView = new FullScreenView(m_model, 0);
        connect(m_fullView, &FullScreenView::viewerClosed,
                this, &GalleryPage::showNext);
    }
    m_fullView->showFullScreen();
    m_fullView->raise();
    m_fullView->activateWindow();
}

void GalleryPage::reloadImages()
{
    refreshImages();
}

void GalleryPage::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    if (m_model && m_model->count() > 0) {
        showNext();
    }
}
