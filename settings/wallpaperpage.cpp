#include "wallpaperpage.h"
#include "settingsservice.h"
#include "appsettings.h"
#include "pageid.h" // 如果独立Demo报错找不到这个，可以注释掉

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QPixmap>
#include <QMessageBox> // 👈 必须包含，用于弹窗提示
#include <QDebug>

WallpaperPage::WallpaperPage(SettingsService *service, QWidget *parent)
    : BasePage(parent)
    , m_service(service)
{
    auto *layout = new QVBoxLayout(this);
    auto *title = new QLabel(QStringLiteral("壁纸（D：至少2张可选）"), this);
    title->setAlignment(Qt::AlignCenter);

    QLabel *preview1 = new QLabel(this);
    QLabel *preview2 = new QLabel(this);
    QPushButton *btn1 = new QPushButton("选择壁纸一", this);
    QPushButton *btn2 = new QPushButton("选择壁纸二", this);
    QPushButton *btnBack = new QPushButton("返回", this);

    // 加载资源图片 (如果显示空白，说明qrc里没有把图打包进来，不影响逻辑测试)
    QPixmap p1(":/assets/wallpapers/wallpaper01.jpg");
    QPixmap p2(":/assets/wallpapers/wallpaper02.jpg");
    preview1->setPixmap(p1.scaled(200, 120, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    preview2->setPixmap(p2.scaled(200, 120, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    
    // 给预览图加个边框方便查看
    preview1->setStyleSheet("border: 1px solid gray;");
    preview2->setStyleSheet("border: 1px solid gray;");

    auto *row1 = new QVBoxLayout;
    row1->addWidget(preview1);
    row1->addWidget(btn1);
    auto *row2 = new QVBoxLayout;
    row2->addWidget(preview2);
    row2->addWidget(btn2);

    auto *hLayout = new QHBoxLayout;
    hLayout->addLayout(row1);
    hLayout->addLayout(row2);

    layout->addWidget(title);
    layout->addLayout(hLayout);
    layout->addWidget(btnBack);

    // 信号槽连接
    connect(btn1, &QPushButton::clicked, this, [=](){
        onWallpaperSelected(0);
    });
    connect(btn2, &QPushButton::clicked, this, [=](){
        onWallpaperSelected(1);
    });
    connect(btnBack, &QPushButton::clicked, this, [=](){
        // 注意：如果你是在独立 settings_demo 里跑，这一句可能会报错
        // 报错的话，把这一句改成 this->close(); 即可
        emit navigationRequested(PageId::Home);
    });
}

void WallpaperPage::applySettings(const AppSettings &settings)
{
    m_currentKey = settings.wallpaperKey;
}

void WallpaperPage::onWallpaperSelected(int index)
{
    if (!m_service) return;
    
    AppSettings s = m_service->current();
    if (index == 0)
    {
        s.wallpaperKey = "wallpaper01";
    }
    else if (index == 1)
    {
        s.wallpaperKey = "wallpaper02";
    }
    
    // 提交更新到 SettingsService
    bool ok = m_service->update(s);
    
    if (ok) {
        // 👇 核心改动：加了这个弹窗，你才能截图作为证据！
        QMessageBox::information(this, "成功", QString("壁纸已成功保存为: %1").arg(s.wallpaperKey));
        qDebug() << "壁纸保存成功：" << s.wallpaperKey;
    } else {
        QMessageBox::warning(this, "错误", "壁纸设置保存失败，参数非法！");
        qDebug() << "壁纸保存失败";
    }
}