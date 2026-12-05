#!/bin/bash
# =============================================================================
# board_probe.sh —— 板端环境只读预检（E 维护，M0 首交付）
# 目的：采集 RK3288 实板的关键环境信息，生成 management/audit/board_probe.log
# 约束：全程只读，不改任何系统配置，无需 root。
# 用法：在板子上执行   bash scripts/board_probe.sh
# =============================================================================

set -u

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
LOG_DIR="$PROJECT_ROOT/management/audit"
mkdir -p "$LOG_DIR"
LOG_FILE="$LOG_DIR/board_probe.log"

log() { echo "$@" | tee -a "$LOG_FILE"; }

# 每次运行覆盖旧日志，保证日志对应最近一次实检
echo "===== 板端环境预检报告 =====" > "$LOG_FILE"

log "[时间] $(date '+%F %T')"
log ""

log "--- 1. 操作系统 ---"
log "[内核] $(uname -a 2>/dev/null || echo 'uname 不可用')"
if [ -r /etc/os-release ]; then
    while IFS= read -r line; do log "[OS] $line"; done < /etc/os-release
else
    log "[OS] /etc/os-release 不可读（可能为精简镜像）"
fi
log ""

log "--- 2. Qt 环境 ---"
QMAKE_BIN=""
for cand in qmake qmake-qt5 /usr/bin/qmake-qt5; do
    if command -v "$cand" >/dev/null 2>&1; then QMAKE_BIN="$cand"; break; fi
done
if [ -n "$QMAKE_BIN" ]; then
    log "[qmake] $("$QMAKE_BIN" --version 2>/dev/null | tr '\n' ' ')"
else
    log "[qmake] 未找到 qmake / qmake-qt5 ！！！需先安装或交叉编译部署（此为阻塞项）"
fi
log "[Qt库] $(ls /usr/lib/*/libQt5Core.so* 2>/dev/null | head -3 || echo '未找到 libQt5Core')"
log "[Qt插件目录] $(ls -d /usr/lib/*/qt5/plugins 2>/dev/null || ls -d /usr/lib/qt5/plugins 2>/dev/null || echo '未找到')"
if [ -d /usr/lib/*/qt5/plugins/platforms ] || [ -d /usr/lib/qt5/plugins/platforms ]; then
    log "[platform插件] $(ls /usr/lib/*/qt5/plugins/platforms/ 2>/dev/null || ls /usr/lib/qt5/plugins/platforms/ 2>/dev/null || echo '无')"
fi
log "[QT_PLUGIN_PATH] ${QT_PLUGIN_PATH:-未设置（使用默认路径）}"
log ""

log "--- 3. 编译工具链 ---"
log "[g++] $(g++ --version 2>/dev/null | head -1 || echo '未安装 g++ ！！！')"
log "[make] $(make --version 2>/dev/null | head -1 || echo '未安装 make ！！！')"
log ""

log "--- 4. 图形会话 ---"
log "[DISPLAY] ${DISPLAY:-未设置（run_board.sh 依赖它，启动图形程序前必须导出）}"
log "[会话类型] ${XDG_SESSION_TYPE:-未知}"
log "[Xorg进程] $(pgrep -c Xorg 2>/dev/null || echo '0')"
log ""

log "--- 5. 输入设备（触摸/鼠标通路） ---"
if [ -r /proc/bus/input/devices ]; then
    grep -E '^(N|H):' /proc/bus/input/devices | head -20 | while IFS= read -r line; do log "[input] $line"; done
else
    log "[input] /proc/bus/input/devices 不可读"
fi
log "[/dev/input] $(ls /dev/input/ 2>/dev/null | tr '\n' ' ' || echo '无')"
log ""

log "--- 6. 多媒体后端（视频解码依赖，重点检查） ---"
if command -v gst-inspect-1.0 >/dev/null 2>&1; then
    log "[GStreamer] $(gst-inspect-1.0 --version 2>/dev/null | head -1)"
    for plugin in playbin avdec_h264 decodebin; do
        if gst-inspect-1.0 "$plugin" >/dev/null 2>&1; then
            log "[GStreamer插件] $plugin 存在"
        else
            log "[GStreamer插件] $plugin 缺失！！！视频可能花屏/黑屏，需补装对应包"
        fi
    done
else
    log "[GStreamer] gst-inspect-1.0 不可用——QMediaPlayer 后端可能不完整（视频功能高危）"
fi
log ""

log "--- 7. 硬件资源 ---"
log "[内存] $(free -h 2>/dev/null | sed -n '2p' || echo '未知')"
log "[磁盘] $(df -h / 2>/dev/null | sed -n '2p' || echo '未知')"
log "[CPU] $(grep -m1 'model name\|Hardware' /proc/cpuinfo 2>/dev/null || echo '未知')"
log ""

log "--- 8. 项目目录结构自检 ---"
log "[项目根] $PROJECT_ROOT"
for p in src tools scripts tests/harness assets; do
    if [ -e "$PROJECT_ROOT/$p" ]; then log "[目录] $p 存在"; else log "[目录] $p 缺失"; fi
done

log ""
log "===== 预检结束 ====="
echo ""
echo "日志已保存：$LOG_FILE"
echo "请截图终端本输出（含上述'日志已保存'行）作为证据之一。"
