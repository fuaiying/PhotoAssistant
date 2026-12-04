#include "fullscreenview.h"

#include "gallerymodel.h"

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QPixmap>
#include <QFileInfo>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QResizeEvent>

FullScreenView::FullScreenView(GalleryModel *model, QWidget *parent)
    : QWidget(parent, Qt::Window | Qt::FramelessWindowHint)
    , m_model(model)
    , m_imageLabel(new QLabel(this))
    , m_hintLabel(new QLabel(this))
    , m_exitButton(new QPushButton(QStringLiteral("退出全屏"), this))
{
    setWindowTitle(QStringLiteral("相册全屏查看"));
    setStyleSheet(QStringLiteral(
        "FullScreenView { background: black; }"
        "QLabel { color: #ffffff; }"
        "QPushButton { background: #333333; color: white; border: 1px solid #666666;"
        " padding: 6px 14px; }"
        "QPushButton:hover { background: #555555; }"));

    m_imageLabel->setAlignment(Qt::AlignCenter);
    m_hintLabel->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    m_exitButton->setCursor(Qt::PointingHandCursor);

    QHBoxLayout *bottom = new QHBoxLayout();
    bottom->addWidget(m_hintLabel, 1);
    bottom->addWidget(m_exitButton);

    QVBoxLayout *root = new QVBoxLayout(this);
    root->setContentsMargins(12, 12, 12, 8);
    root->addWidget(m_imageLabel, 1);
    root->addLayout(bottom);

    connect(m_model, &GalleryModel::currentIndexChanged,
            this, &FullScreenView::updateImage);
    connect(m_model, &GalleryModel::imagesChanged,
            this, &FullScreenView::updateImage);
    connect(m_exitButton, &QPushButton::clicked,
            this, &FullScreenView::closeView);

    updateImage();
}

FullScreenView::~FullScreenView()
{
}

void FullScreenView::updateImage()
{
    const QString path = m_model->currentImagePath();
    if (path.isEmpty()) {
        m_imageLabel->setText(QStringLiteral("没有可显示的图片"));
    } else {
        QPixmap pix(path);
        if (pix.isNull()) {
            m_imageLabel->setText(QStringLiteral("图片无法读取"));
        } else {
            m_imageLabel->setPixmap(pix.scaled(m_imageLabel->size(),
                                               Qt::KeepAspectRatio,
                                               Qt::SmoothTransformation));
        }
    }
    const QString name = QFileInfo(path).fileName();
    m_hintLabel->setText(QStringLiteral("%1 / %2  -  %3    ← → 切换图片    Esc / 双击退出")
                         .arg(m_model->currentIndex() + 1)
                         .arg(m_model->count())
                         .arg(name));
}

void FullScreenView::showNext()
{
    m_model->next();
}

void FullScreenView::showPrevious()
{
    m_model->previous();
}

void FullScreenView::closeView()
{
    close();
    emit viewerClosed();
}

void FullScreenView::keyPressEvent(QKeyEvent *event)
{
    if (!event) {
        return;
    }
    switch (event->key()) {
    case Qt::Key_Escape:
        closeView();
        break;
    case Qt::Key_Right:
        showNext();
        break;
    case Qt::Key_Left:
        showPrevious();
        break;
    default:
        QWidget::keyPressEvent(event);
        break;
    }
}

void FullScreenView::mouseDoubleClickEvent(QMouseEvent *event)
{
    Q_UNUSED(event);
    closeView();
}

void FullScreenView::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    updateImage();
}
