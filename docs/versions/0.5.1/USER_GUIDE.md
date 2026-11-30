# Saki 0.5.1 用户指南

0.5.1 修复 USB 连接另一台电脑时，已绑定 BLE Host 重试导致设备反复弹出 `BLE ready`
等提示的问题。USB 成功同步完整快照后，设备暂停 BLE；USB 断开两秒后再允许 BLE 回退。

## 从 0.5.0 升级

先按根目录 [Quick Start](../../../README.md#quick-start) 下载、校验并刷入 0.5.1 release
固件。只更新 Mac Host 不能修复旧设备固件。升级不需要清空 Flash、重新配对或重装 hooks。

在已有源码目录更新 Host，使正式版本保持一致：

```zsh
git fetch --tags
git checkout v0.5.1
host/.venv/bin/pip install -e host
scripts/saki-service.zsh restart
```

需要独占设备运行 `doctor` 等诊断时先停止常驻 Host，结束后恢复。烧录和重启的 K0/RST
步骤沿用 Quick Start，端口必须每次动态确认。正常升级保留 BLE 绑定、主题和用户设置。

## 兼容与日常使用

0.5.0 Host 与 0.5.1 固件兼容；0.5.1 Host 连接旧固件时协议保持兼容，但设备仍可能反复
弹出 BLE 提示。USB 线仅供电、或 USB Host 尚未成功提交完整快照时，BLE 仍可使用。

K2 的手动断开/恢复、配对和清除绑定手势不变；它们不能越过 USB 优先级接管显示。
Codex / Claude Code hooks、主题、会话保留和隐私规则继续见
[0.5.0 用户指南](../0.5.0/USER_GUIDE.md)。
