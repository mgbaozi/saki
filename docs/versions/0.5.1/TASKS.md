# Saki 0.5.1 任务与验证记录

> 更新：2026-11-30。
> [SPEC](./SPEC.md) · [IMPLEMENTATION](./IMPLEMENTATION.md) · [USER_GUIDE](./USER_GUIDE.md)

## 修复与验证

- [x] 固件 USB 权威及两秒宽限期暂停 BLE 广播/连接，并在接管后断开旧 BLE 连接。
- [x] 自动 BLE 提示不能覆盖 USB，K2 操作提示保留。
- [x] 独立 Host session、宽限期、失败/成功抢占及 UI policy 原生 C/Unity 回归。
- [x] 提交前审查修正固定时间戳；原生用例以非零启动时间运行。
- [x] 修复提交 `4f1092f` 的 dev 固件经用户授权刷入，烧录校验、USB hello/心跳/运行指标
  检查通过；Host 服务恢复并确认使用 USB。用户反馈实测未发现问题。
- [x] 0.5.1 的 Host、固件和脚本版本一致；`scripts/check.zsh` 通过，189 项测试、Ruff
  和 whitespace 检查通过，包含使用 ASan/UBSan 的原生 C 回归。
- [x] dev、release 和 Unity 构建通过；dev/release 分别报告 `0.5.1-dev` / `0.5.1`。
- [x] candidate 包的合并/分离镜像对应、包内与外层 ZIP SHA-256、版本、归档内容、
  10 份许可证/来源文件及文本隐私检查通过，无本机路径或真实设备标识。

## 构建与封包摘要

2026-11-30：dev 镜像 `0x154c90`，app 分区剩余 31%；release 镜像 `0x134d50`，剩余
38%；Unity 镜像 `0x44e00`。补齐 ESP-IDF、NimBLE、TinyCrypt、cJSON、LVGL、TinyUSB
许可证与厂家 BSP 来源说明，并将这些文件全部纳入校验和。dev/release 重配置与 Unity
构建的 ESP-IDF 进程查询受 macOS 沙箱限制，授权重试后通过，未操作设备。

正式包使用 `scripts/package-release.zsh --final` 从干净 release-prep 提交重建，脚本校验
Host/固件版本及 Git 状态；`BUILD-INFO.txt` 记录提交。tag 和 GitHub Release 指向该提交，
发布附件为正式 ZIP 与外层 `.sha256`，实际发布入口见 [v0.5.1](https://github.com/mgbaozi/saki/releases/tag/v0.5.1)。

前述真机证据来自版本号为 `0.5.0-dev` 的修复镜像；0.5.1 版本元数据更新后未重新刷入。
Unity 只构建、未刷入执行；未执行完整跨电脑恢复/K2/触摸/计时矩阵、长期 soak 或睡眠唤醒
矩阵。完整工程门槛统一进入 [1.0](../../ROADMAP.md#10-发布前真机门槛)，不作为本版悬挂验收。
