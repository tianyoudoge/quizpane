<div align="center">
  <img src="apps/desktop-qt/resources/app-icon.png" width="128" alt="QuizPane 小窗刷题图标">
  <h1>小窗刷题 · QuizPane</h1>
  <p><strong>工作空档做两道，题目放在桌角，想收就收。</strong></p>
  <p>轻巧刷题 · 一键收起 · 接着上次继续做</p>
  <p>
    <a href="https://github.com/tianyoudoge/quizpane/stargazers"><img src="https://img.shields.io/github/stars/tianyoudoge/quizpane?logo=github&label=Stars" alt="GitHub Stars"></a>
    <a href="https://github.com/tianyoudoge/quizpane/forks"><img src="https://img.shields.io/github/forks/tianyoudoge/quizpane?logo=github&label=Forks" alt="GitHub Forks"></a>
    <a href="https://github.com/tianyoudoge/quizpane/releases/latest"><img src="https://img.shields.io/github/v/release/tianyoudoge/quizpane?label=Release" alt="Latest Release"></a>
    <a href="https://github.com/tianyoudoge/quizpane/actions/workflows/release.yml"><img src="https://github.com/tianyoudoge/quizpane/actions/workflows/release.yml/badge.svg?branch=master" alt="Cross-platform Build"></a>
    <a href="LICENSE"><img src="https://img.shields.io/badge/License-PolyForm%20Noncommercial-2f7d75" alt="PolyForm Noncommercial License"></a>
  </p>
  <p>
    <a href="https://github.com/tianyoudoge/quizpane/releases/latest">下载最新版</a> ·
    <a href="#三分钟开始刷题">开始使用</a> ·
    <a href="#已实现与正在完善">已实现与计划</a> ·
    <a href="#developer-guide">Developer Guide</a>
  </p>
</div>

---

## 把刷题放到空档里

工作时总会有几分钟：等消息、等会议、等编译、摸一会儿鱼。小窗刷题不想占掉你的桌面，只把一套题放在角落里。做一题、看一眼解析，然后继续干活；需要收起来时，按一下快捷键就行。

它不替你许愿“轻松上岸”，只想帮你把那些零碎时间攒成真正的练习量。

<div align="center">
  <img src="docs/images/quizpane-catalog.png" width="380" alt="小窗刷题选择练习界面">
  <p><sub>导入题库后，选一个分类和题量，就能开始。</sub></p>
</div>

## 现在就能用什么？

| 你想做的事 | 小窗刷题现在的表现 |
|---|---|
| 利用空档刷几题 | 在桌面角落打开题目；选完答案可自动进入下一题 |
| 有人来了先收起来 | 默认按 <kbd>Ctrl</kbd> + <kbd>Shift</kbd> + <kbd>H</kbd> 隐藏，再按一次回来 |
| 题目太长看不全 | 直接滚动题目内容，翻题和交卷按钮始终在手边 |
| 下班前没做完 | 答案和用时会随草稿保存，下次打开可以继续 |
| 想知道哪部分最费时间 | 做题时看本题和当前模块的累计用时，交卷后打开“用时明细”查看各模块和每道题 |
| 换一套题或换个方向 | 可以安装、切换、删除多个题库 |
| 做完想知道哪里错了 | 交卷后逐题看自己的答案、正确答案和解析 |
| 自己手里有资料 | 用“题库制作器”把 TXT、Markdown、Word、PDF 整理成可安装题库；题图、公式选项和共享材料会随题保留 |
| 想边看课边刷题 | 安装“网课伴侣”浏览器扩展，把当前课程视频收进独立小窗；小窗刷题收起或恢复时，课程视频也会一起处理 |

小窗可以拖到顺手的位置，也可以选小、中、大三种大小。它不会替你抢走整个屏幕。

## 三分钟开始刷题

### 1. 下载“小窗刷题”

到 [最新版 Releases](https://github.com/tianyoudoge/quizpane/releases/latest) 下载与你的电脑对应的文件：

| 你的电脑 | 选择的文件 |
|---|---|
| Mac（M1/M2/M3/M4） | `QuizPane-macos-arm64.dmg` |
| Intel Mac | `QuizPane-macos-x86_64.dmg` |
| Windows 10/11 64 位 | `QuizPane-windows-x64-portable.zip` |
| Windows 7 SP1 64 位 | `QuizPane-windows7-x64-portable.zip` |
| Windows 7 SP1 32 位 | `QuizPane-windows7-x86-portable.zip` |
| Linux、统信 UOS、银河麒麟 x64 | `QuizPane-linux-x86_64.deb`；也可选 `.tar.gz` / `.tar.xz` |

Mac 打开 DMG 后把应用拖进“应用程序”；Windows 完整解压绿色版 ZIP 后运行 `QuizPane/小窗刷题.exe`；Linux 优先安装 `.deb`，也可完整解压后运行 `QuizPane.AppDir/AppRun`。不要只把压缩包里的单个程序文件拖出来运行。

### 更新程序

在小窗右上角菜单或托盘菜单选择 **检查更新…**。Windows 会下载绿色版 ZIP、核对
SHA-256，退出后自动覆盖程序目录并重启；macOS 会下载 DMG 并替换当前 `.app` 后
重启。若 macOS 的应用程序目录没有写权限，会打开 DMG 供手动拖拽覆盖。Linux 目前
只打开官网下载页。更新不会修改题库、练习记录、云解析设置或其他用户数据。

> Windows 7 SP1 提供独立的 x64/x86 兼容包；Windows 7 已停止安全支持，请在真实设备验证后使用。Linux ARM64、macOS 10.14/10.15 暂无可用版本。统信 UOS、银河麒麟目前是 Linux x64 兼容构建，尚未完成官方认证和真机验收。

### 2. 装一份题库

题库文件的后缀是 `.quizpane-provider`。拿到文件后任选一种方式：

1. 点右上角三横线 → **题库管理** → **添加题库…**；
2. 直接把题库文件拖到小窗上。

装好后选题目分类和题量，点击开始。做完交卷，就能看解析。

**单题和模块计时**会在题目显示时自动开始。回到做过的题会接着计时，隐藏、最小化或离开做题页会暂停。窗口仍可见时，切到其他应用会继续计时。

默认按题目分节统计，没有分节时整次练习算一个模块。混合卷可点“划分模块”，输入名称和本次练习的起止题号，例如把第 1–20 题标为“言语理解”。已用时间会跟着题目一起归入新模块，划分只对本次练习生效。

**做题时的三个小工具**

- **排除选项**。右键点文字或图片即可划掉选项，再次右键恢复。左键或数字键选中时会自动解除排除。已选中的答案不能直接划掉。
- **题干划线**。点底栏的荧光笔，再拖选题干文字。重新选中已标记的文字可取消划线。也可以在普通模式下选中文字后右键操作，或右键清除本题划线。
- **桌面草稿纸**。点底栏的记事本图标，或在小窗内按 F2。按住鼠标左键书写，可用橡皮、撤销、重做、清空和不透明度滑块。草稿纸获得焦点时按 Esc 收起。隐藏小窗时，草稿纸也会一起隐藏。

每题有独立的标记和草稿纸。它们随未完成的练习保存在本机，翻题或恢复练习时可继续使用。交卷成功后会随草稿清除。

目前请只导入来源可信、内容有合法授权的题库文件。公开仓库不附带任何未经授权的商业题库或登录协议。

### 3. 有自己的资料？打开“题库制作器”

不想自己写代码，也可以把自己的 TXT、Markdown、Word 或 PDF 资料整理成题库。在小窗刷题菜单中选择“制作自己的题库”，按向导添加资料；题目与答案分在两个文件时可以配对添加，也可以明确选择“仅题目”。一整套题库的答案模式保持一致：要么都有答案，要么都不导入答案。

规则会先整理题号、题干、选项和答案；题图、公式选项、资料分析材料与下划线/填空版式会保留原卷附件，并集中放进复核页。你可以逐题编辑、按类别批量确认、手动重新裁图。完成后，题库会自动交给当前运行的小窗刷题并进入选择题数页面，制作器随即关闭。

默认全程在本机解析，不需要联网也不需要配置任何密钥。如果资料是扫描件，或含统计图表、图形选项这类复杂版面，可以在“设置 → 云解析设置…”填一个 [MinerU](https://mineru.net) Token 并勾选允许上传，改用云端版面识别提高识别率；选择云解析时该份文档会被上传到 MinerU 服务处理，涉密材料请只用本地解析。

### 4. 边看网课？安装“网课伴侣”

“小窗刷题网课伴侣”是 Chrome / Edge 扩展，用来把正在播放的课程视频放进独立的浏览器小窗。它只在你点击绑定后读取当前页面标题和视频播放状态，用于暂停、恢复和视频聚焦；不会下载视频，也不会上传 Cookie、课程正文或视频地址。

1. 在[官网网课伴侣页面](https://xutianyou.cc/quizpane/course-companion.html)下载 `QuizPane-course-companion.zip`，并**完整解压**；
2. 先启动小窗刷题，再在 Chrome 地址栏打开 `chrome://extensions`，或在 Edge 打开 `edge://extensions`；
3. 打开页面中的“开发者模式”，点击“加载已解压的扩展程序”，选择刚才解压出来的文件夹；
4. 打开课程播放页，点击浏览器右上角的“小窗刷题网课伴侣”图标，再点 **绑定并进入视频聚焦小窗**。

首次绑定某个课程网站时，浏览器会要求授权当前站点；同意后扩展才能控制这个页面的标准 HTML5 视频。之后可在扩展弹窗里暂停/继续、显示视频小窗或放回原浏览器。Windows 的真实浏览器小窗路径支持 Chrome / Edge 109+；macOS 的实验捕获诊断仍需要 116+。跨域 iframe 或站点自定义播放器的兼容性会因课程平台而异。**Linux（含 UOS、银河麒麟）暂不支持小窗视频置顶/镜像**，X11 与 Wayland 后端尚未实现。

## 用起来顺手的小细节

- 做完一道单选题会自动进入下一题；要改答案时，手动回到上一题即可。
- 题目和解析用不同的颜色显示，交卷后更容易扫到重点。
- 点标题栏的图钉，可以让题目一直留在最上面；不需要时再点一下关闭。
- 老板键可以在“三横线 → 老板键设置…”里改掉。默认是 `Ctrl + H`。
- 关闭软件不等于丢进度；草稿会保留。需要登录的题库也会分别保留自己的登录状态。

## 已实现与正在完善

### 已经可以使用

- 小窗答题：选题、做题、交卷、逐题看解析；
- 自动保存草稿，支持恢复未完成练习；
- 题库的添加、切换、删除和拖入安装；
- 一键隐藏、系统托盘、Mac 菜单、三档大小和固定在屏幕前面；
- 本地示例题库，以及从文本、Word、PDF 整理题库的制作器；支持有答案/无答案整套题库、图片/公式选项、共享材料与作答结果长图；
- 题库制作完成后自动交接给已运行的小窗刷题；没有运行实例时启动同一安装包内的主程序；
- Chrome / Edge 网课伴侣扩展：绑定当前课程页面的视频，进入浏览器视频聚焦小窗，并能随小窗刷题的隐藏/显示操作同步暂停、收起或恢复；
- Windows 10/11 x64、Windows 7 SP1 x64/x86 兼容包、Apple Silicon Mac、Intel Mac、Linux x64 的构建产物；

### 正在完善，暂不承诺可用

- 题库市场和一键找题库；
- 首批经授权的在线题库及扫码登录接入；
- 更多资料格式：CSV、JSON、QTI；
- 统信 UOS、银河麒麟与 Windows 7 的持续真机验收，Linux ARM64、旧版 macOS 支持；
- 题库签名、来源审核、投诉和下架机制。

## 常见问题

### 为什么打开后没有题？

小窗刷题不自带商业题库。先安装一份可信的题库文件，或用题库制作器做自己的题库。

### 关闭以后，答案和登录会丢吗？

不会。未完成的练习会保存；不同题库的登录信息也会分开保存。删除题库时默认仍保留这些数据，彻底清除数据的入口还在完善。

### 网课伴侣支持哪些浏览器和课程？

Windows 上支持 Chrome、Edge 109+；macOS 的实验捕获诊断需要 116+。扩展只在你手动绑定后控制当前课程页的标准 HTML5 `<video>`；普通课程播放页通常可以使用。若播放器放在跨域 iframe 中，或课程平台使用了特殊播放器，视频聚焦、暂停和恢复能力可能受浏览器或站点限制。

### Mac 提示无法打开怎么办？

请先确认文件来自本仓库 Release，并核对同页面的 SHA-256。当前 Mac 包尚未完成 Apple Developer ID 公证，第一次可右键应用选择“打开”；不要为了运行一个应用而关闭整台电脑的安全保护。

### 这是完全免费的开源软件吗？

个人和符合许可定义的非商业使用免费。源码公开可读；商业使用需要单独授权，详见 [LICENSE](LICENSE)。

---

<a id="developer-guide"></a>

# 开发者文档

普通用户读到这里就够了。下面是源码构建、Provider 开发和平台贡献说明。

第一次接触 C++/Qt，建议先阅读面向 Java Web 开发者的
[`架构与 Code Review 导读`](docs/架构与Provider开发导读.md)，再从窗口源码开始审查。

## 工程结构

```text
quizpane/
├── apps/desktop-qt/       # Qt Widgets 桌面 Host
├── apps/bank-studio/      # 独立题库制作器（历史内部目录名）
├── core/                  # 答题、草稿和图片处理领域逻辑
├── sdk/                   # Provider ABI、加载器和安装器
├── providers/demo/        # 完全离线的示例题库
├── integrations/browser-extension/ # Chrome / Edge 网课伴侣扩展
├── tools/bank-generator/  # 本地题库生成器（开发中）
├── tests/                 # 自动测试
├── packaging/             # 平台打包资源
├── scripts/               # macOS/Windows/Linux 构建脚本
└── docs/                  # 架构与构建文档
```

需要 CMake 3.24+、Ninja、C++20 编译器和 Qt 6.5+，包含 Core、Widgets、Network、WebSockets、Core5Compat 与 Pdf。
二维码和 ZIP 依赖由 CMake FetchContent 自动拉取，不需要手工复制第三方源码。
依赖已锁定到不可变 commit。离线构建时可提前准备两份源码，并在配置时传入
`-DFETCHCONTENT_SOURCE_DIR_QRCODEGEN_SOURCE=/path/to/QR-Code-generator`
和 `-DFETCHCONTENT_SOURCE_DIR_MINIZ_SOURCE=/path/to/miniz`，配置阶段不会联网。
默认启用 PCH，并自动使用已安装的 `sccache`/`ccache`；需要加速干净构建时可用
`cmake --preset fast && cmake --build --preset fast` 启用 Unity Build。
Pull Request CI 使用 `ci` preset（Release + Unity + 全量测试）；正式平台打包脚本
使用 `release` preset（Release + OCR + 可移植 CPU 基线 + 全量测试，关闭 Unity）。

## macOS 开发构建

```bash
brew install cmake ninja qt qt5compat qtwebsockets tesseract tesseract-lang
git clone git@github.com:tianyoudoge/quizpane.git
cd quizpane
export CMAKE_PREFIX_PATH="$(brew --prefix qt);$(brew --prefix qt5compat);$(brew --prefix qtwebsockets)"
cmake --preset dev
cmake --build --preset dev
ctest --preset dev
```

默认构建启用 Tesseract C++ OCR（包括 Win7 x86/x64）；OCR 包同时携带 `chi_sim`、
`eng` 语言数据，不依赖 Python、外部脚本或用户另行安装运行库。自行构建时需先
安装 Tesseract 开发库和这两份语言数据；只有明确需要精简体积时才配置
`-DQUIZPANE_ENABLE_TESSERACT_OCR=OFF`。

## 本地诊断包与日志

官方 Release 默认不启用文件诊断日志，也不携带调试符号。本地需要排查崩溃或
非预期行为时，使用 DEBUG 打包开关；产物文件名会附加 `-debug`：

```bash
# macOS
DEBUG_BUILD=1 ./scripts/build-macos.sh

# Linux / UOS / 银河麒麟
DEBUG_BUILD=1 ./scripts/build-uos.sh
```

```powershell
# Windows
.\scripts\build-windows.ps1 -QtRoot C:\Qt\6.8.0\msvc2022_64 -DebugBuild
```

也可直接给 CMake 配置 `-DQUIZPANE_ENABLE_DIAGNOSTIC_LOGGING=ON`。DEBUG 包使用
`RelWithDebInfo`，保留符号并写入最多三份日志（当前文件及 `.1`、`.2`，每份
5 MiB）。默认只记录文件名、Provider/任务 ID、阶段、数量、耗时、HTTP 状态、
错误和崩溃栈，日常通常只有几十到几百 KiB。

只有需要排查解析输出时才开启详细载荷：macOS/Linux 使用
`DEBUG_BUILD=1 VERBOSE_LOGS=1`，Windows 追加 `-DebugBuild -VerboseLogs`。
此时每份提取文本最多记录 64 KiB、最终候选题库最多 128 KiB。
API Key、Authorization 和 Token 始终自动脱敏。

| 平台 | 日志目录 |
|---|---|
| macOS | `~/Library/Application Support/QuizPane/logs/` |
| Windows | `%LOCALAPPDATA%\QuizPane\logs\` |
| Linux/UOS/麒麟 | `${XDG_DATA_HOME:-~/.local/share}/QuizPane/logs/` |

主程序日志名为 `quizpane-debug.log`，题库制作器为
`question-maker-debug.log`。正常退出时最后一行包含 `session end exit=clean`；
缺少该标记通常意味着进程崩溃、被强制结束或被系统杀掉。

DEBUG 菜单中会出现“查看调试日志…”。macOS/Linux 的致命信号堆栈分别写到
`quizpane-crash.log`、`question-maker-crash.log`，最多记录 128 帧；Windows
对应生成 `quizpane-crash.dmp`、`question-maker-crash.dmp`，可用 DEBUG 包内
的 PDB 在 Visual Studio 或 WinDbg 中查看完整线程和调用栈。Release 不安装这些
处理器，也不生成上述文件。

运行公开 Demo Provider：

```bash
./build/dev/apps/desktop-qt/小窗刷题.app/Contents/MacOS/小窗刷题 \
  --provider ./build/dev/providers/demo/libquizpane_provider_demo.dylib
```

生成 macOS 发布包：

```bash
./scripts/build-macos.sh
```

生成浏览器扩展发布包：

```bash
bash ./scripts/package-extension.sh
# 产物：dist/quizpane-course-companion.zip
```

## Windows 10/11 构建

在 Visual Studio 2022 x64 Developer Prompt 中：

```powershell
git clone git@github.com:tianyoudoge/quizpane.git
cd quizpane
.\scripts\build-windows.ps1 -QtRoot C:\Qt\6.8.0\msvc2022_64
```

## Windows 7 SP1 x64/x86 兼容构建

Win7 使用 Qt 5.15.2 与 MSVC 2019/v142，不能运行上面的 Qt 6 包。在相应架构的
Visual Studio 2019 Developer Prompt 中执行。x64 使用 Qt 5.15.2 `msvc2019_64`：

```powershell
.\scripts\build-windows7.ps1 -QtRoot C:\Qt\5.15.2\msvc2019_64
```

32 位使用 Qt 5.15.2 `msvc2019`：

```powershell
.\scripts\build-windows7.ps1 -Architecture x86 -QtRoot C:\Qt\5.15.2\msvc2019
```

产物分别为 `dist/windows7/QuizPane-windows7-x64-portable.zip` 和
`dist/windows7/QuizPane-windows7-x86-portable.zip`。兼容包会将 v142 VC++ 与 UCRT
运行库一并放入应用目录，无需另外安装 Visual C++ 运行库。制作器支持 TXT、Markdown、
DOCX 和 PDF；PDF 功能使用随包的 Qt5Pdf。Win7 x86/x64 强制包含本地 OCR，
扫描或转曲 PDF 可通过随包的 Tesseract 与中英文模型离线提取文字，无需另外安装 OCR。
Win7 不提供无 OCR 构建：脚本和 Actions 没有关闭入口，CMake 拒绝关闭制作器、PDF 或 OCR。

首次构建联网下载并校验固定的 Tesseract 5.5.2、Leptonica 1.85.0 和中英文模型；
运行识别不联网。依赖使用同一 v142 工具链按目标架构单独编译为静态库，关闭
x86 SIMD、OpenMP、网络、压缩包和外部图片解码依赖，避免混用 Win10/v143 库。
本地默认产物统一输出到 `dist/windows7/`，文件名按 x64/x86 区分。
当前上游不承诺 Win7 支持，因此固定源码构建和 CI 通过均不能代替 Win7 SP1 实机验收。

`Test Windows 7 desktop package` 无 OCR 开关；手动构建、普通 CI、PR 和 Release 均强制包含 OCR。
流水线在中文路径解压 ZIP，清空模型环境变量，验证实际扫描页 OCR、损坏模型错误和已知
Win8+ API 导入；测试 Artifact 名含 `ocr-test`。正式 Release 同样启用 OCR 并验证解压后的包。
OCR 只补充正文提取能力，复杂题本的题号、答案表和共享材料仍需复核。

这条构建线面向 Windows 7 SP1 x64/x86，并配套维护 Chrome/Edge 109 网课伴侣：
课程标签页会被移入真实浏览器 popup，再由桌面端置顶、隐藏和恢复，不依赖 116
才具备的 tabCapture 跨上下文能力。由于 Windows 7 已结束安全支持，请在干净 Win7
SP1 设备和 Chrome/Edge 109 上完成本文档列出的冒烟验收后再投入日常使用。

配套扩展可单独执行 `bash scripts/package-extension.sh` 打包。Actions 中有两条
互不影响的测试流水线：`Test Windows 7 desktop package` 验证并上传桌面 ZIP，
`Test Chrome 109 extension package` 验证并上传
`QuizPane-course-companion-chrome109.zip`。

## UOS 与银河麒麟构建

```bash
sudo apt install build-essential cmake ninja-build pkg-config \
  qt6-base-dev qt6-base-private-dev libx11-dev libsecret-1-dev
```

UOS：

```bash
./scripts/build-uos.sh
```

银河麒麟：

```bash
DISTRO_ID=kylin DIST_DIR="$PWD/dist/kylin" ./scripts/build-uos.sh
```

Linux 可以共用较老的 ABI 构建基线，但 x86_64、ARM64 必须分别编译，并在每一个声明支持的目标系统上真机验收。详细说明见 [`docs/题库管理与跨平台构建打包指南.md`](docs/题库管理与跨平台构建打包指南.md)。

## Provider 开发

Provider 使用稳定 C ABI，Host 与 Provider 通过 UTF-8 JSON RPC 交互。最小实现参考 [`providers/demo`](providers/demo) 和 [`docs/架构与Provider开发导读.md`](docs/架构与Provider开发导读.md)。

公开 Provider 必须：

- 拥有接口、题目、图片和解析的必要授权；
- 声明网络、安全凭据和本地文件权限；
- 不读取其他 Provider 的凭据；
- 不包含 Cookie、Token、抓包或无授权内容；
- 分别为目标操作系统和 CPU 架构构建。

## 题库制作器与本地题库

题库制作器是正式随客户端分发的本地工具，不需要把 PDF 上传到服务器。它支持
TXT、Markdown、DOCX、文字型/扫描型 PDF（扫描页使用本机 OCR）；可把题目与答案
分别配对，也可导入整套无答案练习题。题库中的原始小题号会保留，题目、答案、解析、
共享材料、题图和图片/公式选项都可随包导出、导入和分享。

复核阶段采用“先规则、后确认”的工作流：结构不完整的题目要求逐项处理；结构完整但
涉及图表、共享材料、下划线或视觉内容的题目按类别集中展示，可批量确认。识别不确定的
题目一律进入复核由人工处理，不会自动补齐成看似完整但内容错误的题目。

MinerU 云解析是可选能力，默认关闭；Token 使用系统凭据库保存（Windows Credential
Manager、macOS 钥匙串、Linux Secret Service），不写入题库文件、配置或日志。

开发者若需单独校验题库源 JSON：

```bash
cmake -S . -B build/dev -G Ninja \
  -DCMAKE_PREFIX_PATH=/path/to/Qt \
  -DQUIZPANE_BUILD_BANK_GENERATOR=ON
cmake --build build/dev --target quizpane-bank-generator
./build/dev/tools/bank-generator/quizpane-bank-generator \
  --validate tools/bank-generator/examples/example-bank.json
```

CSV/QTI 导入、`.quizpane-bank` 分块压缩、签名、加密和图形化向导仍在开发。

## 参与平台构建

我们需要 Intel macOS、Windows 10/11、Windows 7 SP1、统信 UOS 和银河麒麟用户帮助构建。提交产物时必须同时提供：

- 对应 Git commit；
- 操作系统、CPU、编译器、Qt 和系统库版本；
- 完整构建命令与测试输出；
- 干净系统启动验收结果；
- SHA-256。

维护者不会直接发布来源不明的二进制。完整流程见 [`CONTRIBUTING.md`](CONTRIBUTING.md)，安全问题见 [`SECURITY.md`](SECURITY.md)。

## English

QuizPane is a compact, native desktop quiz window designed to stay in a corner instead of taking over the screen. It supports translucent always-on-top UI, a global hide/show hotkey, draft recovery, multiple question-bank Providers, submission, and per-question explanations.

### Install

Each `QuizPane-*` download includes both the floating quiz client and Question Maker. Choose `macos-arm64` for Apple Silicon, `macos-x86_64` for Intel Macs, `windows-x64-portable.zip` for 64-bit Windows 10/11, `windows7-x64-portable.zip` or `windows7-x86-portable.zip` for Windows 7 SP1, or `linux-x86_64` for Linux/UOS/Kylin. Extract the complete Windows ZIP before running `QuizPane/小窗刷题.exe`; do not run a copied-out executable by itself. Question Maker adds finished local banks directly to QuizPane. Windows 7 packages are maintained as a separate compatibility build; verify them on the target device before use, as Windows 7 is no longer security-supported. Linux ARM64 and macOS 10.14/10.15 are not supported by the current release.

The current build is an unnotarized technical preview. Verify the SHA-256 published with the release and do not disable Gatekeeper globally.

### Use

1. Add a trusted question-bank Provider;
2. choose a category and question count;
3. answer questions in the floating window;
4. submit the attempt;
5. review the correct answer and explanation;
6. press `Ctrl+H` to hide or restore the window globally.

### Build

```bash
cmake --preset dev
cmake --build --preset dev
ctest --preset dev
```

See the Chinese developer sections above, [`CONTRIBUTING.md`](CONTRIBUTING.md), and [`docs/题库管理与跨平台构建打包指南.md`](docs/题库管理与跨平台构建打包指南.md) for full platform instructions.

## 许可证 / License

QuizPane 使用 [PolyForm Noncommercial License 1.0.0](LICENSE)。个人及符合定义的非商业用途免费；广告版、企业集成、收费发行和其他商业用途需要书面授权。联系 **xutianyoubupt@foxmail.com**，详见 [`COMMERCIAL_LICENSE.md`](COMMERCIAL_LICENSE.md)。

QuizPane is licensed under the [PolyForm Noncommercial License 1.0.0](LICENSE). Qualifying personal and noncommercial use is free. Commercial use requires a separate written license; see [`COMMERCIAL_LICENSE.md`](COMMERCIAL_LICENSE.md).

Third-party dependencies retain their own licenses. The QR encoder is based on Project Nayuki's MIT-licensed QR Code generator.

<sub>如果小窗刷题帮你省下了一点时间，也欢迎随意请作者喝杯咖啡：[微信收款码](website/src/assets/support/wechat-payment.jpg) · [支付宝收款码](website/src/assets/support/alipay-payment.jpg)。</sub>
