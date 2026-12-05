#!/bin/bash
# =============================================================================
# package_release.sh —— 制作最终发布包（E 维护，M4 实测后完善）
# 通过条件：含源码、配置、素材、构建运行说明与证据，不含本机缓存或绝对路径。
# 状态：骨架版。M4 阶段按 release/README.txt 复现结果再打磨。
# 用法：bash scripts/package_release.sh
# =============================================================================

set -eu

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
OUT_DIR="$PROJECT_ROOT/release"
STAGE="$OUT_DIR/PhotoAssistant_release_tmp"

mkdir -p "$STAGE"

# 1) 源码与配置（排除构建产物与缓存，杜绝绝对路径泄露）
rsync -a \
    --exclude 'build-board/' --exclude 'build-smoke/' \
    --exclude '*.o' --exclude '*.pro.user*' \
    --exclude '.git/' \
    "$PROJECT_ROOT/src" "$PROJECT_ROOT/tests" \
    "$PROJECT_ROOT/scripts" "$PROJECT_ROOT/docs" \
    "$STAGE/" 2>/dev/null || cp -r "$PROJECT_ROOT/src" "$STAGE/"

# 2) 素材（含各成员 sources.txt 版权说明）
[ -d "$PROJECT_ROOT/assets" ] && cp -r "$PROJECT_ROOT/assets" "$STAGE/"

# 3) 说明与证据
cp "$PROJECT_ROOT/release/README.txt" "$STAGE/" 2>/dev/null || true
cp "$PROJECT_ROOT/docs/maintenance.txt" "$STAGE/" 2>/dev/null || true
[ -d "$PROJECT_ROOT/evidence" ] && cp -r "$PROJECT_ROOT/evidence" "$STAGE/"

# 4) 自检：包内不得出现开发机绝对路径
if grep -rn -E '/home/|C:/|C:\\' "$STAGE" --include='*.h' --include='*.cpp' --include='*.pro' --include='*.pri' --include='*.txt' >/dev/null 2>&1; then
    echo "[PKG] 错误：发现绝对路径残留！发布包不合格，请先清理上述文件再打包。"
    grep -rn -E '/home/|C:/|C:\\' "$STAGE" --include='*.h' --include='*.cpp' --include='*.pro' --include='*.pri' --include='*.txt'
    exit 1
fi

echo "[PKG] 暂存目录就绪：$STAGE"
echo "[PKG] 请手工确认内容后，按老师要求命名为 班级-02-组长学号-姓名.zip 再压缩提交。"
echo "[PKG] 注意：demo.mp4 需实拍后手动放入 release/，本脚本不生成视频。"
