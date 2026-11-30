# Saki 0.5.1 工程实施

> 更新：2026-11-30。
> [SPEC](./SPEC.md) · [TASKS](./TASKS.md) · [USER_GUIDE](./USER_GUIDE.md)

## 仲裁与连接准入

`main` 在仲裁锁内、单项/多 Session 提交及 deadline 推进后，把权威 transport 同步给 BLE。
只有完整快照提交成功才获得 USB 权威；USB 宽限期内权威不变，期满才允许 BLE 回退。

BLE 使用受临界区保护的持久优先标志和待处理标志，由 worker 停止广播、断开现有连接或
恢复广播，不依赖可能满载的控制队列。GAP 连接准入在发布连接句柄前再次检查优先标志，
阻止与 USB 接管并发的连接；该标志独立于 K2 暂停、绑定和配对窗口。

## 提示与测试

UI policy 在消费通知时过滤 USB 快照上的自动等待/连接提示，并在每轮 UI 更新中清除
USB 接管前已有的同类覆盖层，保留手动 K2 操作提示。空列表视图同样受 USB 权威保护。
Host 无法观察另一台电脑的 USB，本问题由固件处理，不更改扫描策略或线协议。

原生 C 和 Unity 共用独立 Host session、USB 宽限期及失败/成功抢占用例。宽限期使用当前
单调时钟，原生测试以非零启动时间执行，避免只在开机前两秒内有效的测试。UI policy
覆盖 USB/离线/BLE、空闲/工作状态以及自动与手动提示。

## 构建与封包

使用 `scripts/check.zsh`、`scripts/build-firmware-profile.zsh dev`、
`scripts/build-firmware-profile.zsh release` 和 `scripts/build-firmware-tests.zsh` 验证。
`scripts/package-release.zsh` 生成 candidate；版本元数据提交且工作区干净后，使用
`scripts/package-release.zsh --final` 重建正式包。包内包含合并/分离镜像、校验和、构建
信息、动态端口烧录说明、依赖锁、项目和第三方声明。原始 validation 产物保持忽略。
