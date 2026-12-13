# AI 编码代理项目入口

> AI 编码代理的项目入口：配置来源、命令导航与项目边界。约束在 `.qoder/rules/`，冲突时以 rules 为准。

## 技术栈与配置来源

精确版本以构建配置为准，本节只记入口。

| 项目 | 配置来源 |
| --- | --- |
| 语言标准、构建工具 | 根 `CMakeLists.txt`（组件库与 demo）；`control/CMakeLists.txt`（control 工程）；未使用 Presets |
| Qt 版本 | 组件库与 demo：Qt 5.14.2 与 Qt 6.x 同一份源码（`ui-kit/README.md`）；control：仅 Qt 5 |
| 测试框架、依赖版本 | `control/tests/CMakeLists.txt`（Qt Test）；组件库与 demo 无测试；Qwt 6.2.0 在 `control/third/qwt-6.2.0` |
| 格式化、静态分析、CI | 均未配置（无 `.clang-format`、`.clang-tidy`、`.github/workflows/`） |

## 项目结构

- `ui-kit/`：可独立搬运的 Qt Widgets 控件，一个目录一个控件（plot / param-table / curve），约定见 `ui-kit/README.md`。
- `ui/`、`main.cpp`、`curve_demo.cpp`：demo 主窗口与两个可执行入口。
- `control/`：独立 CMake 工程（机械臂控制客户端），不被根构建引用，截至 2026-12-12 未纳入 Git 跟踪；文档在 `control/docs/`。
- 根目录未建立 `docs/`、`tests/`、`scripts/`。

## 开发命令

已有命令只在原处维护，下列为导航（PowerShell 执行，不含凭据）。

- 构建（组件库与 demo）：`README.md`「构建」，在仓库根执行，`-DCMAKE_PREFIX_PATH` 指向 Qt。
- 构建（control）：`control/README.md`「构建」，在 `control/` 执行；Linux 为 PCIe 后端，需先构建 Totamotion SDK。
- 测试（control）：`control/tests/README.md`「无设备回归测试」，需 `-DCONTROL_BUILD_TESTS=ON`，offscreen 运行。
- 组件库与 demo 测试、覆盖率、格式化、静态检查：未配置或不适用。

环境要求：现有构建目录使用 Visual Studio 17 2022（x64）。2026-12-12 核实本机仅有 Qt 6.8.3（`D:/Qt/6.8.3/msvc2022_64`），control 默认的 `D:/QT/5.14.2/msvc2017_64` 已不存在：组件库与 demo 可构建，control 须先恢复 Qt 5.14.2。

Sanitizer 验证：项目未配置 CI，当前无执行渠道。

## 关键边界

### 不可触碰

- **只做指令范围内的事**：范围外的修改与更新，不论级别与大小，先说明并征得同意再动手；发现问题先报告并给出选项，不擅自处理。范围界定见 `.qoder/rules/工程总纲.md`「授权与变更边界」。

### 不可修改的目录/文件

- `control/third/qwt-6.2.0/`、`control/wincontrol/third/qwt-6.2.0/`：Qwt 6.2.0 第三方源码副本，升级或补丁按 `.qoder/rules/C++构建与依赖规范.md` 处理。
- `control/server/`：CraneServer 服务端源码参考副本，不参与构建，协议以其对齐。
- `control/libtotamotion003.so.3`、`control/libtotamotion003.so.3.0.0`：Totamotion SDK 预编译产物。

### 本地验证

- **测试由用户启动**：未获要求时不编译、不运行程序，也不编写、修改或运行测试；你认定完成后再更新测试并执行，不扩展到安装依赖、部署或启动外部服务。细则见 `.qoder/rules/工程总纲.md`「授权与变更边界」。
- 不得编造命令或未执行的验证结果；环境不满足时如实标注“未执行”及原因。
