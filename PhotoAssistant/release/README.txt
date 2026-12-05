==================================================================
PhotoAssistant 最终发布包说明（E 维护，M4 定稿）
通过条件：其他成员能按本说明在干净目录复现构建与运行。
状态：骨架版
==================================================================

一、包内容
  src/               源码与全部 .pri
  tests/harness/     各成员独立 demo
  scripts/           预检/构建/运行/打包脚本
  assets/            素材（photos / videos / wallpapers，各含 sources.txt）
  docs/              budget.tsv、maintenance.txt
  evidence/          真实证据（按命名规范）
  demo.mp4           实板演示视频（3-5 分钟，含异常恢复）

二、板端构建（普通用户，无需 root）
  1. bash scripts/board_probe.sh        # 环境预检
  2. bash scripts/build_board.sh        # 构建（在 build-board 中，make -j2）
  3. export DISPLAY=:0                  # 沿用已有图形会话
  4. bash scripts/run_board.sh main     # 运行主程序

三、验证要点
  - 主页时间走动、日历跨月、壁纸切换生效
  - 相册轮播；损坏图片弹窗提示不闪退
  - 视频播放；坏视频错误提示后可恢复
  - 设置非法值拦截；.ini 正确生成

四、已知问题
  [待 M4 填写真实内容]
