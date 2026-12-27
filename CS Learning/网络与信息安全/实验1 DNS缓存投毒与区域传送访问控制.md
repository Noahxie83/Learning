---
title: "实验1 DNS缓存投毒与区域传送访问控制"
date: '2026-11-11'
date_source: 原始资料日期
subject: 计算机基础
note_type: 实验笔记
course: 网络与信息安全
tags:
  - 领域/计算机基础
  - 类型/实验笔记
  - 课程/网络与信息安全
aliases:
  - 实验1 DNS缓存投毒与AXFR访问控制
  - DNS安全与区域传送控制
cssclasses:
  - learning-note
  - subject-cs
  - learning-study
---

# 实验1 DNS缓存投毒与区域传送访问控制

%% learning-vault-navigation:v1 %%
> [!abstract]- 笔记导航
> 目录：[[CS Learning/网络与信息安全/网络与信息安全导航|网络与信息安全导航]]
> 下一篇：[[CS Learning/网络与信息安全/实验2 DDoS攻击原理与防御分析|实验2 DDoS攻击原理与防御分析]]

> [!abstract] 实验目标与核心结论
> 本实验在隔离的三个 Linux `network namespace`（`server` / `attacker` / `tester`，位于 `192.168.187.0/24`）上部署 BIND9，系统验证了 **本地 Hosts 解析优先级、全球 DNS 分级迭代委派链、递归缓存投毒的竞态与匹配条件，以及权威区域传送（AXFR）从 `allow-transfer { any; }` 收紧至 `none` 的访问控制对照**。实验同时揭示了现代解析器（BIND 9.20.24）源端口随机化（约 30.8 位组合熵）与 TXID 失配切 TCP 机制对盲发投毒的天然防御效果。

> [!tip]- 核心要点速查
> | 实验主题 | 核心协议 / 工具 / 配置 | 关键实测结论 |
> | :--- | :--- | :--- |
> | **名称解析优先级** | `/etc/hosts` $\to$ DNS（`/etc/resolv.conf`） | `127.0.0.1 www.google.com` 劫持明文 HTTP 返回本机 Apache2；HTTPS 因证书校验仍会拦截告警 |
> | **分级解析与资源记录** | `dig +norecurse` / `dig +trace` / `nslookup -type=mx` | 完整迭代经过「根服务器 $\to$ TLD（`.com`）$\to$ 权威服务器」；RR 四元组 `(Name, Value, Type, TTL)` |
> | **递归缓存投毒条件** | 未缓存查询 + 源 IP/端口 + 16 位 TXID + 抢先时序 + 无 DNSSEC | 盲发 4067 轮零命中（30.8 位熵 + 低时延）；在可观测路径 + 1.2 s 模拟延迟下首轮命中并写入 `dump.db` |
> | **AXFR 区域传送风险** | `QTYPE=AXFR (252)` 基于 **TCP 53**，由 `allow-transfer` 独立管控 | `any` 下单次请求泄露区域全部 7 条不同记录（首尾 SOA 共 8 行）；改 `none` 后 AXFR 返回 `REFUSED (5)` |
> | **策略隔离与生产加固** | `allow-transfer` vs. `allow-query`；IP ACL / TSIG / DNSSEC / SPR / DoT·DoH | 关闭 `allow-transfer` 不影响普通 UDP/TCP A 与 MX 解析；生产含从库时应配白名单 + TSIG + 隐藏主库 |

---

## 一、实验拓扑与核心原理

### 1.1 隔离网络拓扑（WSL2 三网络命名空间）

实验基于 Ubuntu 26.04.1 LTS（WSL2）使用三个独立 `network namespace` 经 `labbr` 网桥与 `veth` 互联，隔离协议栈与路由规则：

| 节点角色 | 命名空间 | 实验 IPv4 地址 | 职责说明 |
| :--- | :--- | :--- | :--- |
| **DNS 服务端（Server）** | `server` | `192.168.187.130/24` | 运行 BIND 9.20.24 与 Apache2，承载 `example.com` 权威区与本地递归解析 |
| **测试观察端（Attacker）** | `attacker` | `192.168.187.131/24` + `203.0.113.53/32` | 承载 RFC 5737 模拟上游权威（`203.0.113.53`，注入可控延迟）及 AXFR/缓存验证 |
| **普通测试机（Tester）** | `tester` | `192.168.187.132/24` | `/etc/resolv.conf` 指向 `192.168.187.130`，用于普通 UDP/TCP 解析与业务回归测试 |

### 1.2 DNS 分级体系与资源记录（RR）
- **操作系统解析顺序**：先查 `/etc/hosts` 静态映射表，未命中时再向 `/etc/resolv.conf` 指定的递归 DNS 发起查询。
- **迭代委派链**：递归解析器从根提示（`root.hints`）起步，依次向**根服务器 $\to$ 顶级域（TLD）服务器 $\to$ 目标权威服务器**逐级获取委派。实测 `dig +trace www.bilibili.com` 依次得到根服务器返回的 13 组 `.com` NS、`.com` 返回的 `bilibili.com` 权威 NS（`ns3/ns4.dnsv5.com`），最终由权威服务器（带 `aa` 标志）返回 `CNAME a.w.bilicdn1.com`（TTL 300）及其 16 条 CDN 边缘节点 A 记录（TTL 90）。
- **资源记录（RR）标准四元组**：`(Name, Value, Type, TTL)`
  - `A`（主机记录，QTYPE=1）：域名 $\to$ IPv4 地址；
  - `CNAME`（别名记录）：别名 $\to$ 规范域名（如 `www.baidu.com` $\to$ `www.a.shifen.com`）；
  - `NS`（域名服务器记录）：指定区域的权威 DNS 服务器；
  - `MX`（邮件交换记录，QTYPE=15）：指定邮件服务器 FQDN 及优先级（数值越小越优先，如实测 `nslookup -type=mx 163.com 223.5.5.5` 返回 3 条优先级 `10` 与 1 条优先级 `50` 的记录）；
  - `SOA`（授权起始记录）：记录主服务器、管理员邮箱、序列号及 Refresh/Retry/Expire/Minimum 同步参数；
  - `PTR`（反向指针记录）：实现 IPv4 到 FQDN 的反向解析（如 `0.168.192.in-addr.arpa`）。

---

## 二、BIND9 关键配置与操作规范

### 2.1 核心配置文件结构
主配置 `/etc/bind/named.conf` 加载全局选项 `/etc/bind/lab/options.conf` 与区域声明 `/etc/bind/lab/zones.conf`：

```text
// /etc/bind/lab/options.conf（实验隔离环境配置，演示缓存机理时关闭 DNSSEC）
options {
    directory "/var/cache/bind";
    dump-file "/var/cache/bind/dump.db";   // rndc dumpdb 缓存转储路径
    edns-udp-size 512;
    listen-on { 127.0.0.1; 192.168.187.130; };
    listen-on-v6 { none; };
    dnssec-validation no;                  // 仅隔离实验关闭；生产环境必须启用
    recursion yes;
    allow-query { any; };
    forwarders { 203.0.113.53; };          // 投毒验证阶段指向隔离模拟上游
    forward only;
};
```

```text
// /etc/bind/lab/zones.conf（基线开放 AXFR 与加固关闭 AXFR 对照）
zone "example.com" {
    type master;
    file "/etc/bind/lab/example.com.db";
    allow-transfer { any; };               // 加固对照阶段仅将此行改为 none
};
```

正向权威区 `example.com.db` 定义 `$TTL 3D`、`SOA`、`NS (ns.example.com.)`、`MX 10 mail.example.com.` 及 `www (192.168.0.101)`、`mail (192.168.0.102)`、`ns (192.168.0.10)`、通配符 `* (192.168.0.100)`；反向区 `192.168.0.db` 定义对应 `PTR` 记录。

### 2.2 配置生效与缓存核验必用命令
1. **语法与区域静态检查**：`sudo named-checkconf`、`sudo named-checkzone example.com /etc/bind/lab/example.com.db`；
2. **热重载配置**：`sudo rndc reconfig`；
3. **缓存清空与内存转储**：BIND9 缓存常驻内存而非实时落盘，核验前须显式执行 `sudo rndc dumpdb -cache` 导出 `/var/cache/bind/dump.db`，每轮重测前用 `sudo rndc flush` 清理旧缓存。

---

## 三、DNS 缓存投毒原理、竞态复现与排查分析

### 3.1 缓存投毒与 Kaminsky 攻击核心机理

递归服务器会在 TTL 有效期内将解析结果缓存在内存中并复用于内网全部客户端。一旦虚假映射写入缓存，访问该域名的用户将面临钓鱼重定向（明文 HTTP 易中招；HTTPS 仍会因缺少受信任 CA 证书触发浏览器拦截）、业务拒绝服务（黑洞 IP）、恶意脚本注入或邮件路由劫持（篡改 MX 记录）。

```mermaid
sequenceDiagram
    participant C as "触发端 / 观察者"
    participant R as "递归 DNS 解析器 (192.168.187.130)"
    participant U as "真实上游权威 (203.0.113.53, 模拟延迟 1.2 s)"
    C->>R: "1. 查询未缓存随机子域 (如 9681120.poison.test)"
    R->>U: "2. 缓存未命中，出站查询 (随机源端口 59000, TXID 0xa460)"
    Note over C,U: "竞态窗口：伪造应答须匹配源 IP、目的端口 59000 与 TXID 0xa460 且抢先到达"
    C-->>R: "3. 抢先送达匹配应答 (A = 1.1.1.1, TTL = 7200) → 写入递归缓存"
    U-->>R: "4. 真实应答 (192.168.0.100) 晚到约 1.158 s → 被解析器丢弃"
    R-->>C: "5. 后续 +norecurse 直接查询命中缓存 (1.1.1.1, TTL 递减)"
```

#### 投毒逻辑抽象（脱敏算法流程）
为突破已有缓存限制（Kaminsky 思想），实验逻辑循环执行四步验证，而非依赖固定已缓存域名：
1. **解析目标父域权威列表**：向递归服务器查询目标父域的 `NS` 及其附加 `A` 记录，确定合法上游源地址集合；
2. **制造未缓存查询（触发出站迭代）**：动态构造随机子域 `<rand>.<parent-zone>` 向递归服务器发起 `A` 查询，迫使其向上游发出出站请求；
3. **应答竞态与字段匹配**：在真实上游应答返回前，向递归解析器对应出站 UDP 端口发送包含匹配事务 ID（`TXID`）、`QR=1` 及伪造 `A` 记录（TTL=7200）的响应；
4. **三重证据交叉核验**：判断投毒是否成立==不能只看客户端单次异常回包==，必须同时比对同一随机子域的：① 脚本验证输出；② 服务端 `rndc dumpdb -cache` 缓存转储记录；③ 带 `+norecurse` 直接查询递归缓存的结果（确认 TTL 连续递减，如实测 `7196 → 7193`）。

> [!note] 区分「客户端近邻欺骗」与「递归缓存投毒」
> 实验中先利用局域网可观测链路下的应答伪造验证了**客户端直接采信伪造应答**（请求与伪造应答 TXID 一致、源 IP 伪装为服务端但源 MAC 属于观察端，仅影响单次客户端查询）；而**递归缓存投毒**的标志是恶意记录写入了递归解析器自身的内存缓存（`dump.db`），波及该解析器服务的全部下游客户端，直至 TTL 到期、`rndc flush` 或服务重启。

### 3.2 排查复盘：为何 4067 轮盲发零命中？

初次在未固定源端口且上游无延迟条件下尝试连续盲猜 TXID，累计运行 **4067 轮仍为 0 命中**。结合 BIND 9.20.24 启动日志与内核参数排查，定位出两大关键机理：
1. **源端口随机化（SPR）叠加 16 位 TXID 构成巨大搜索空间**：核查 `net.ipv4.ip_local_port_range` 与 BIND 日志显示出站 UDP 端口范围为 `32768–60999`（共 28,232 个端口，约 **14.8 位熵**），叠加 16 位 TXID 后理论组合空间达 **30.8 位（约 18 亿种可能）**，盲猜少量报文命中率近乎为零；
2. **极低环回时延 + BIND 9.20.24 失配切 TCP 行为**：本地 `netns` 链路 RTT $< 0.5\text{ ms}$，未注入延迟时真实上游应答极速返回，伪造包难以赢得竞态；且 BIND 9.20.24 收到来自预期服务器但 TXID 不匹配的 UDP 应答时，可观测到其转而使用 TCP 重查该上游，进一步压缩了盲发窗口。

在模拟上游注入 `1.2 s` 确定性延迟并在可观测路径下读取真实出站端口（`59000`）与 TXID（`0xa460`）后，首轮验证即完整复现了竞态领先约 `1.158 s` 写入缓存的全过程（明确界定：该复现验证的是「可观测路径 + 竞态领先」下的缓存污染机理，不代表攻破了 SPR + TXID 随机盲猜）。

---

## 四、DNS 区域传送（AXFR）风险与访问控制对照

### 4.1 协议机理与风险分析
**完整区域传送（AXFR, RFC 5936）**设计用于主权威服务器（Primary Master）向辅助服务器（Secondary Slave）全量同步区域数据，采用 **TCP 53** 传输、`QTYPE = AXFR (252)`。由于协议本身缺乏强内置认证，若错误配置 `allow-transfer { any; };`，任何外部主机都能一条命令批量拖出该区域全部主机名、内部服务、邮件网关（MX）与隐藏子域，大幅降低攻击者信息收集门槛，高并发 AXFR 还可消耗服务器 CPU 与上行带宽。

### 4.2 `any` vs. `none` 对照实测结果

仅修改 `example.com` 区域块的 `allow-transfer`（其余监听、区域数据与 `allow-query` 保持不变），通过 `named-checkconf && rndc reconfig` 热加载后对照验证：

| 验证项 | `allow-transfer { any; };`（基线） | `allow-transfer { none; };`（加固） | 结论说明 |
| :--- | :--- | :--- | :--- |
| **攻击端 AXFR 请求** (`dig @192.168.187.130 example.com AXFR`) | 成功返回 **8 条记录**（首尾 SOA 作边界，实际泄露区域全部 7 条不同记录） | 返回 `Transfer failed.`，抓包响应码为 **`REFUSED (5)`** | 区域批量泄露通道被精准阻断 |
| **攻击端 TCP 普通 A 查询** (`+tcp +norecurse`) | 返回 `192.168.0.101`（`NOERROR (0)`） | 返回 `192.168.0.101`（`NOERROR (0)`） | 排除了「TCP 53 端口不通或服务宕机」造成的假阳性误判 |
| **测试机 UDP A / TCP A / MX 查询** | 正常返回 `192.168.0.101` 与 `10 mail.example.com.` | 正常返回 `192.168.0.101` 与 `10 mail.example.com.` | 关闭区域传送对普通域名解析**零影响** |

> [!warning] 常见配置陷阱：`allow-transfer` 与 `allow-query` 绝不可混淆
> 普通 A/MX 查询与 AXFR 共用标准 `QUERY` 操作码（`Opcode 0`），区别仅在 `QTYPE`（A=1、MX=15、AXFR=252）。在 BIND9 应用层中，`allow-query` 管辖常规解析，`allow-transfer` 独立管辖区域传送。误将 `allow-query` 设为 `none` 会直接瘫痪该区域的全部正常解析服务！

---

## 五、体系化纵深防御与企业级实践

### 5.1 防御 DNS 缓存投毒的四层工程对策
1. **部署 DNSSEC（RFC 4033）**：基于非对称公钥密码学为资源记录提供数字签名（`RRSIG`）与信任锚链式校验，从根源识别伪造或篡改应答（生效前提：权威区完整签名 + 递归解析器配置信任锚并开启 `dnssec-validation`）。
2. **启用 UDP 源端口随机化（SPR）**：最大化临时出站端口熵值（约 14.8 位）叠加 16 位 TXID（合计 ~30.8 位），大幅抬升盲猜成本（需防范 NAT 端口池过小削弱熵值）。
3. **DNS 0x20 大小写随机编码**：利用域名大小写不敏感特性，在请求中随机混排字母大小写并要求应答严格按原样回显，额外增加校验熵。
4. **传输加密（DoT / DoH）**：在客户端至递归解析器之间建立 TLS/HTTPS 加密隧道防窃听与路径篡改。*(能力边界：DoT/DoH 仅保护局部传输链路且默认服务端单向认证，无法替代端到端数据来源真实性验证，仍须配合 DNSSEC。)*

### 5.2 企业级生产环境区域传送（AXFR）安全规范
单机无从库时可将 `allow-transfer` 设为 `none`；但在包含辅助从服务器（Slave）的生产架构中，一刀切设为 `none` 会破坏主从同步，应落实三项最佳实践：
1. **基于 IP 的精确 ACL 白名单**：
   ```text
   acl "slave-dns-servers" { 192.168.187.132; };
   zone "example.com" {
       type master;
       file "/etc/bind/lab/example.com.db";
       allow-transfer { slave-dns-servers; };
   };
   ```
2. **部署 TSIG 事务签名（RFC 2845）**：在主从服务器间配置共享对称密钥，对 AXFR/IXFR 会话进行密码学认证，防范 IP 源地址伪造与中间人篡改。
3. **采用隐藏主库（Hidden Master）架构**：主权威服务器部署于受控内网不对公网开放，仅由面向公网的辅助服务器提供外部查询响应，从物理与网络边界切断外部对主库的直接 AXFR 探测。
