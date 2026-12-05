#!/bin/bash
# =============================================================================
# run_board.sh —— 在已有图形会话中启动应用（E 维护，M2 实测）
# 通过条件：检查二进制和 assets 路径后才启动；保留用户自己的 DISPLAY 设置。
# 用法：bash scripts/run_board.sh [smoke|main] [应用参数...]
#   smoke  → 启动冒烟程序 build-board/qt_smoke
#   main   → 启动主程序   build-board/PhotoAssistant（默认）
# =============================================================================

set -eu

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"

MODE="${1:-main}"
shift 2>/dev/null || true

# 前置检查 1：二进制是否存在
case "$MODE" in
    smoke) APP_BIN="$PROJECT_ROOT/build-board/qt_smoke" ;;
    main)  APP_BIN="$PROJECT_ROOT/build-board/PhotoAssistant" ;;
    *)     echo "[RUN] 未知模式：$MODE（可选 smoke / main）"; exit 1 ;;
esac
if [ ! -x "$APP_BIN" ]; then
    echo "[RUN] 错误：$APP_BIN 不存在或不可执行。请先运行 scripts/build_board.sh 构建。"
    exit 1
fi

# 前置检查 2：assets 目录（ResourcePaths 默认按二进制同级/环境变量定位）
ASSETS_DIR="${PHOTOASSISTANT_ASSETS:-$PROJECT_ROOT/assets}"
if [ ! -d "$ASSETS_DIR" ]; then
    echo "[RUN] 警告：assets 目录 $ASSETS_DIR 不存在。"
    echo "[RUN]       冒烟程序仍可启动（验证'资源缺失提示而非闪退'），"
    echo "[RUN]       或用 --assets-dir 指定实际素材目录。"
fi

# 红线：绝不覆盖用户已设置的 DISPLAY，只做提醒
if [ -z "${DISPLAY:-}" ]; then
    echo "[RUN] 错误：DISPLAY 未设置。请在已有图形会话的终端中运行，"
    echo "[RUN]       例如先执行：export DISPLAY=:0"
    exit 1
fi
echo "[RUN] 使用 DISPLAY=$DISPLAY（沿用用户设置，不覆盖）"

echo "[RUN] 启动：$APP_BIN $*"
exec "$APP_BIN" "$@"
