// C 的独立视频 Demo；不依赖 A 的主窗口或 B/D 的业务模块。
// 返回入口测试离页释放；音量输入模拟 applySettings 调用，不保存设置。
#include <QApplication>
#include <QDebug>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QSpinBox>
#include <QStackedWidget>
#include <QVBoxLayout>
#include <QWidget>

#include "appsettings.h"
#include "videopage.h"
#include "resourcepaths.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    qInfo() << "[C][video_demo] startup, Qt:" << qVersion();
    ResourcePaths::initialize(app.arguments());

    AppSettings settings = AppSettings::defaults();
    QWidget window;
    window.setWindowTitle(QStringLiteral("视频模块独立测试 (C)"));
    window.resize(800, 660);
    auto *windowLayout = new QVBoxLayout(&window);
    auto *volumeRow = new QHBoxLayout;
    auto *volumeLabel = new QLabel(QStringLiteral("测试音量（模拟配置变更）："), &window);
    auto *volume = new QSpinBox(&window);
    volume->setRange(0, 100);
    volume->setSuffix(QStringLiteral("%"));
    volume->setSingleStep(10);
    volume->setKeyboardTracking(false); // 输入后按 Enter，再传递完整数值。
    volume->setValue(settings.volume);
    volume->setMinimumHeight(44);
    volume->setMinimumWidth(120);
    volumeLabel->setBuddy(volume);
    volumeRow->addWidget(volumeLabel);
    volumeRow->addWidget(volume);
    volumeRow->addStretch();
    windowLayout->addLayout(volumeRow);

    auto *pages = new QStackedWidget(&window);
    windowLayout->addWidget(pages);
    auto *page = new VideoPage(pages);
    auto *away = new QWidget(pages);
    auto *layout = new QVBoxLayout(away);
    auto *hint = new QLabel(QStringLiteral("已离开视频页。请观察是否还有声音，再重新进入测试。"), away);
    hint->setWordWrap(true);
    auto *enter = new QPushButton(QStringLiteral("重新进入视频页"), away);
    enter->setMinimumHeight(44);
    layout->addWidget(hint); layout->addWidget(enter); layout->addStretch();
    pages->addWidget(page); pages->addWidget(away);
    QObject::connect(page, &BasePage::navigationRequested, &window,
                     [page, away, pages](PageId target) {
        if (target != PageId::Home) return;
        page->onPageLeave();
        pages->setCurrentWidget(away);
    });
    QObject::connect(enter, &QPushButton::clicked, &window, [page, pages]() {
        pages->setCurrentWidget(page);
        page->onPageEnter();
    });
    QObject::connect(volume, static_cast<void (QSpinBox::*)(int)>(&QSpinBox::valueChanged),
                     &window, [page, &settings](int value) {
        settings.volume = value;
        page->applySettings(settings);
        qInfo() << "[C][video_demo] applied test volume" << value;
    });
    QObject::connect(&app, &QCoreApplication::aboutToQuit, page, &VideoPage::onPageLeave);
    page->applySettings(settings);
    page->onPageEnter();
    window.show();
    return app.exec();
}
