#include "settingspage.h"
#include "settingsservice.h"
#include "appsettings.h"
#include "pageid.h"

#include <QVBoxLayout>
#include <QLabel>
#include <QSpinBox>
#include <QComboBox>
#include <QPushButton>
#include <QMessageBox>
#include <QCheckBox>
#include <QDebug>

SettingsPage::SettingsPage(SettingsService *service, QWidget *parent)
    : BasePage(parent)
    , m_service(service)
{
    qDebug() << "【调试】SettingsPage 构造函数执行";
    auto *layout = new QVBoxLayout(this);

    auto *title = new QLabel(QStringLiteral("设置（D：轮播模式/播放参数）"), this);
    title->setAlignment(Qt::AlignCenter);

    auto *labInterval = new QLabel("轮播间隔(ms) 500~60000", this);
    auto *spinInterval = new QSpinBox(this);
    spinInterval->setObjectName("spinInterval");
    spinInterval->setRange(500, 60000);

    auto *chkAutoPlay = new QCheckBox("自动轮播", this);
    chkAutoPlay->setObjectName("chkAutoPlay");

    auto *labVol = new QLabel("音量 0~100", this);
    auto *spinVol = new QSpinBox(this);
    spinVol->setObjectName("spinVol");
    spinVol->setRange(0, 100);

    auto *labMode = new QLabel("轮播模式", this);
    auto *comboMode = new QComboBox(this);
    comboMode->setObjectName("comboMode");
    comboMode->addItem("顺序", 0);
    comboMode->addItem("随机", 1);

    auto *btnApply = new QPushButton("应用", this);
    auto *btnBack = new QPushButton("返回主页", this);

    layout->addWidget(title);
    layout->addWidget(labInterval);
    layout->addWidget(spinInterval);
    layout->addWidget(chkAutoPlay);
    layout->addWidget(labVol);
    layout->addWidget(spinVol);
    layout->addWidget(labMode);
    layout->addWidget(comboMode);
    layout->addWidget(btnApply);
    layout->addWidget(btnBack);

    connect(btnApply, &QPushButton::clicked, this, &SettingsPage::onApplyClicked);
    connect(btnBack, &QPushButton::clicked, this, [=]() {
        emit navigationRequested(PageId::Home);
    });

    // 绑定服务信号，页面跟着配置刷新
    connect(btnApply, SIGNAL(clicked()), this, SLOT(onApplyClicked()));

    // 页面初始化加载当前配置
    applySettings(m_service->current());
}

void SettingsPage::applySettings(const AppSettings &settings)
{
    QSpinBox *spinInterval = findChild<QSpinBox *>("spinInterval");
    QSpinBox *spinVol = findChild<QSpinBox *>("spinVol");
    QCheckBox *chkAutoPlay = findChild<QCheckBox *>("chkAutoPlay");
    QComboBox *comboMode = findChild<QComboBox *>("comboMode");

    if (spinInterval) spinInterval->setValue(settings.slideIntervalMs);
    if (chkAutoPlay) chkAutoPlay->setChecked(settings.autoPlay);
    if (spinVol) spinVol->setValue(settings.volume);
    if (comboMode)
    {
        int targetMode = settings.loopMode;
        for (int i = 0; i < comboMode->count(); ++i)
        {
            if (comboMode->itemData(i).toInt() == targetMode)
            {
                comboMode->setCurrentIndex(i);
                break;
            }
        }
    }
}



void SettingsPage::onApplyClicked()
{
    qDebug() << "===== 进入 onApplyClicked =====";
    if (!m_service)
    {
        qDebug() << "m_service 是空！";
        return;
    }

    QSpinBox *spinInterval = findChild<QSpinBox *>("spinInterval");
    QSpinBox *spinVol = findChild<QSpinBox *>("spinVol");
    QCheckBox *chkAutoPlay = findChild<QCheckBox *>("chkAutoPlay");
    QComboBox *comboMode = findChild<QComboBox *>("comboMode");

    if (!spinInterval || !spinVol || !chkAutoPlay || !comboMode)
    {
        qDebug() << "控件查找失败！";
        return;
    }

    AppSettings s = m_service->current();
    s.slideIntervalMs = spinInterval->value();
    s.autoPlay = chkAutoPlay->isChecked();
    s.volume = spinVol->value();
    s.loopMode = comboMode->currentData().toInt();

    qDebug() << "准备提交："
             << s.slideIntervalMs
             << s.autoPlay
             << s.volume
             << s.loopMode;

    bool ok = m_service->update(s);
    qDebug() << "update 返回 ok =" << ok;

    if (!ok)
    {
        QMessageBox::warning(this, "提示", "配置值非法，已忽略本次修改");
    }
    else
    {
        QMessageBox::information(this, "成功", "设置已保存成功！");
    }
}