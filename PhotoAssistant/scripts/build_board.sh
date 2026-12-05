#!/bin/bash
# =============================================================================
# build_board.sh —— 板端本地构建（E 维护，M1 实测）
# 通过条件：普通用户（非 root）在 build-board 目录中构建成功，默认并行 2 任务。
# 用法：bash scripts/build_board.sh          # 构建主程序
#       bash scripts/build_board.sh smoke    # 构建冒烟程序
# =============================================================================

set -eu

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
LOG_DIR="$PROJECT_ROOT/management/audit"
mkdir -p "$LOG_DIR"

# 选择可用的 qmake
QMAKE_BIN=""
for cand in qmake qmake-qt5 /usr/bin/qmake-qt5; do
    if command -v "$cand" >/dev/null 2>&1; then QMAKE_BIN="$cand"; break; fi
done
if [ -z "$QMAKE_BIN" ]; then
    echo "[BUILD] 错误：未找到 qmake。请先运行 scripts/board_probe.sh 确认 Qt 环境。" \
        | tee -a "$LOG_DIR/qt_build_error.log"
    exit 1
fi

MODE="${1:-main}"

# 统一在 build-board 中构建，源码树保持干净
BUILD_DIR="$PROJECT_ROOT/build-board"
mkdir -p "$BUILD_DIR"
cd "$BUILD_DIR"

if [ "$MODE" = "smoke" ]; then
    echo "[BUILD] 构建冒烟程序（qt_smoke）"
    LOG_FILE="$LOG_DIR/qt_smoke_build.log"
    # 完整保留 qmake 与 make 输出（任务单 E12 要求）
    "$QMAKE_BIN" ../tools/qt_smoke/qt_smoke.pro 2>&1 | tee "$LOG_FILE"
else
    echo "[BUILD] 构建主程序（PhotoAssistant）"
    LOG_FILE="$LOG_DIR/build_board.log"
    "$QMAKE_BIN" ../src/PhotoAssistant.pro 2>&1 | tee "$LOG_FILE"
fi

make -j2 2>&1 | tee -a "$LOG_FILE"

echo ""
echo "[BUILD] 构建完成，完整日志：$LOG_FILE"
