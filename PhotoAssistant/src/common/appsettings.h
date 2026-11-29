#ifndef APPSETTINGS_H
#define APPSETTINGS_H

#include <QString>

// =============================================================================
// appsettings.h —— 公共配置快照（D 冻结字段，A/B/C/D 只读引用）
// -----------------------------------------------------------------------------
// 【M0 接口冻结：字段名、类型、单位一经确认，所有模块保持一致，不得各自另建结构。】
//
// 字段单位约定（写进注释，避免“秒/毫秒”口径不一致导致答辩扣分）：
//   slideIntervalMs  轮播间隔，单位：毫秒；合法范围 500..60000
//   autoPlay         是否自动轮播；false 表示手动切换
//   loopMode         轮播顺序：0=顺序 1=随机（D 在设置页修改，B 读取）
//   volume           音量，单位：百分比 0..100（C 读取）
//   wallpaperKey     壁纸标识（相对 key，如 "wallpaper01"），不是磁盘绝对路径；
//                    实际路径由 E 的 ResourcePaths 统一解析，杜绝开发机绝对路径。
//
// 调用方式：
//   * 读取配置：D 的 SettingsService 对外提供 current()/load()，返回本结构体。
//   * 配置变更：D 发 settingsChanged(AppSettings)，主窗口收到后调用每个页面
//     BasePage::applySettings(settings)，让 B/C/A 同步最新值。
//   * 非法值保护：校验在 D 的 SettingsService 内完成，非法值不覆盖原配置。
// =============================================================================

struct AppSettings
{
    int     slideIntervalMs = 3000;      // 轮播间隔（毫秒），默认 3 秒
    bool    autoPlay        = true;      // 是否自动轮播
    int     loopMode        = 0;         // 0=顺序 1=随机
    int     volume          = 70;        // 音量百分比 0..100
    QString wallpaperKey    = QStringLiteral("wallpaper01"); // 壁纸相对标识

    // 便于测试与默认值发布：各模块 Demo 用 defaults() 即可独立运行，无需等待 D。
    static AppSettings defaults()
    {
        return AppSettings();
    }
};

#endif // APPSETTINGS_H
