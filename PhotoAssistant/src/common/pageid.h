#ifndef PAGEID_H
#define PAGEID_H

// =============================================================================
// pageid.h —— 全工程统一的页面编号（A 维护，所有人只读引用）
// -----------------------------------------------------------------------------
// 作用：
//   主窗口 MainWindow 用 QStackedWidget 存放所有页面，页面编号就是它在栈里的下标。
//   任何页面想跳转到别处，都发 navigationRequested(PageId) 信号，不要自己 new 窗口。
// 使用约定：
//   1) 这里的枚举顺序必须与 MainWindow::setupPages() 里 addWidget 的顺序完全一致。
//   2) 新增页面：A 在这里加枚举项，并在 addWidget 时保持相同顺序，其他人不改本文件。
//   3) 禁止用魔法数字（如 setCurrentIndex(2)），一律用 PageId 强转，便于重构。
// =============================================================================

enum class PageId : int {
    Home      = 0,   // 主页（A）
    Calendar  = 1,   // 日历（A）
    Gallery   = 2,   // 相册/轮播（B）
    Video     = 3,   // 视频（C）
    Settings  = 4,   // 设置（D）
    Wallpaper = 5,   // 壁纸（D）
    PageCount = 6    // 页面总数（边界检查用，勿改动其含义）
};

#endif // PAGEID_H
