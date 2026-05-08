# 示教器网络修改笔记 (192.168.1.245)

## 任务目标
按照示教器标准流程，将设备 `192.168.1.245` 的静态网关修改为 `192.168.1.24`。

## 操作步骤 (Buildroot 系统)

### 1. 远程连接设备
```bash
ssh root@192.168.1.245
# 密码：1234
```

### 2. 编辑前备份配置文件
在进行任何修改前，先对网卡配置文件进行备份：
```bash
cp -a /etc/network/interfaces /etc/network/interfaces.bak_$(date +%Y%m%d_%H%M%S)
```

### 3. 修改静态配置
编辑 `/etc/network/interfaces` 文件（对应网卡 `eth1`）：
```text
auto eth1
iface eth1 inet static
address 192.168.1.245
netmask 255.255.255.0
gateway 192.168.1.24
```
**注意**：网关必须与 IP 地址处于同一网段（此处均为 `192.168.1.x`）。

### 4. 使更改生效
执行网卡重启命令使配置生效：
```bash
ifdown eth1 2>/dev/null || true
ifup eth1
```
*提示：如果远程连接断开，请确保开发机也在同一网段。*

### 5. 验证状态
```bash
route -n
```
确认 `0.0.0.0` 的 Gateway 列显示为 `192.168.1.24`。

## 故障排查
- 如果出现 `169.254.x.x` 地址，请检查 `interfaces` 文件语法及物理连接。
- 若 `ifup` 报错，可尝试手动清理路由后重新添加：
  ```bash
  ip route del default
  ip route add default via 192.168.1.24 dev eth1
  ```
