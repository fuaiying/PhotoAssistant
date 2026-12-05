==================================================================
management/audit/ —— 真实审计日志目录（E 维护）
==================================================================
⚠️ 本目录所有日志必须是实板真实运行产物，严禁手编伪造。
模板文件（board_probe.log 等）首行均标注"模板"，实测后由脚本覆盖。

- board_probe.log     → 由 scripts/board_probe.sh 在实板生成（E11）
- qt_smoke_build.log  → 由 scripts/build_board.sh smoke 生成，保留完整 qmake+make 输出（E12）
- qt_smoke_run.log    → 冒烟运行时用脚本重定向生成（E13）：
                          bash scripts/run_board.sh smoke 2>&1 | tee management/audit/qt_smoke_run.log
                        内容须与 evidence/ 中的截图一一对应。
