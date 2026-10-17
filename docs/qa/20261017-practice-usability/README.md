# 做题窗口 UI 回归 · 2026-10-17

基线：master `dae78bc`，工作分支 `codex/practice-window-usability` 的未提交改动。
平台：macOS arm64。安装版为 `/Applications/小窗刷题.app`；Qt6 Release 和 Qt5 兼容构建。

## 安装版交互

通过桌面自动化操作已有「MinerU 直连验收」本地题库：

- 选择包含已做题目，开始两题练习。
- 第一题选择 B，选中状态和已答计数更新，自动翻到第二题。
- 第二题选择 C，自动出现交卷确认气泡。
- 确认交卷，解析页显示「2 / 2 题正确」。
- 打开「查看作答结果」，长图完整显示两题及 B/C 选择；关闭预览后返回解析页。

未调用 AI 服务，没有发送题目或密钥。

## Qt 控件回归与截图

以下截图由真实 Qt 控件在 offscreen 平台渲染，**不是安装版的实机截图**。

| 检查项 | 覆盖与结果 |
|---|---|
| 窗口宽度与阅读大小 | 320/380/460/560px，12/14/16/18/20/22/24px；深浅主题；无横向撑宽，长句和连续英文词换行，所需高度未截断 |
| 作答保持 | 调整字号不改变窗口尺寸或已选答案；单选互斥、多选切换通过 |
| 阅读面板 | 连续 A−/A+、滑杆、旧设置恢复、端点禁用、预览与正文同步、自动保存、恢复默认、完成、右方向键及 Esc 通过 |
| 拖拽回退 | 底边只调高度、右下角调宽高、最小尺寸限制通过 |
| 解析/选题/公式 | solution_page_controller_test、question_navigator_test、ai_response_format_test 通过 |

Qt6 UI 相关 CTest：4/4 通过；Qt5 做题页专项：1/1 通过。
修复后完整 Release 打包测试 37/37 通过，签名校验通过，已覆盖安装至 `/Applications/小窗刷题.app`。

![深色长选项](practice-dark-long.png)
![浅色长选项](practice-light-long.png)
![深色选中反馈](practice-dark-selected.png)
![浅色选中反馈](practice-light-selected.png)
![深色阅读面板，最大档](reading-dark.png)
![浅色阅读面板，最大档](reading-light.png)

## 本轮发现并修复

`WrappedOptionButton` 自绘文字使用普通 `QPalette::ButtonText`，忽略 QSS 的
`:checked` 文字颜色。选中反馈只剩轻微背景变化，背景透明时尤为明显。

现保留 `QTextLayout` 的换行测量，逐行交由 Qt 的 `CE_PushButtonLabel` 绘制，
让 Qt 正确解析选中/禁用伪状态的文字颜色；保留内容中的字面量 `&`。
新增像素回归：选中前不含指定测试前景色，选中后必须出现；修复前失败、修复后通过。

## 尚未完成的实机项目

无边框置顶主窗口的图标按钮没有可靠响应桌面自动化的 AX 点击；坐标拖拽此前返回
`windowNotFoundAtPosition`。因此标题栏「阅读大小」入口、外部点击关闭弹窗、
真实鼠标缩放和多显示器弹窗定位不能据此认定通过。面板内部及缩放回退由上面的
Qt 控件测试覆盖；Windows/Linux 原生缩放同样未在本轮实机验收。
