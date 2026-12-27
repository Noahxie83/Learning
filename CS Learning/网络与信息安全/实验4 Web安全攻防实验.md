---
title: "实验4 Web安全攻防实验"
date: '2026-12-16'
date_source: 原始资料日期
subject: 计算机基础
note_type: 实验笔记
course: 网络与信息安全
tags:
  - 领域/计算机基础
  - 类型/实验笔记
  - 课程/网络与信息安全
aliases:
  - 实验4 Web安全攻防与DVWA分析
  - DVWA漏洞原理与Web安全防护
cssclasses:
  - learning-note
  - subject-cs
  - learning-study
---

# 实验4 Web安全攻防实验

%% learning-vault-navigation:v1 %%
> [!abstract]- 笔记导航
> 目录：[[CS Learning/网络与信息安全/网络与信息安全导航|网络与信息安全导航]]
> 上一篇：[[CS Learning/网络与信息安全/实验3 加解密（AES与RSA）与TLS抓包分析|实验3 加解密（AES与RSA）与TLS抓包分析]] · 下一篇：[[CS Learning/网络与信息安全/实验5 区块链数据存证与完整性验证|实验5 区块链数据存证与完整性验证]]

> [!abstract] 实验目标与核心结论
> 本实验在两台 KVM/QEMU 虚拟机组成的 `10.77.4.0/24` 隔离二层广播域中部署 **DVWA（Damn Vulnerable Web Application）** 靶场（Apache 2.4.41 + PHP 7.4.3 + MariaDB 10.3.39），围绕 **弱口令暴力破解（Brute Force）、SQL 注入（手动与自动化检测）、基于 ARP 无状态缺陷的中间人流量观测、以及三类跨站脚本（反射型 / 存储型 / DOM 型 XSS）** 展开原理剖析、源码对照与安全加固总结。所有漏洞的根因均指向明文传输与弱认证、数据与代码边界缺失、链路层缺乏身份校验及输出未按上下文编码。

> [!tip]- 核心要点速查
> | 实验模块 | 漏洞根因（DVWA Low 源码 / 协议缺陷） | 关键实测验证现象 | 核心修复与防御机制 |
> | :--- | :--- | :--- | :--- |
> | **暴力破解 (Brute Force)** | GET 明文传参 + 无盐 MD5 + 无失败锁定/延时/验证码 | 响应状态同为 HTTP 200，命中口令页面长 **4925 B** vs. 失败基准 **4882–4883 B** | HTTPS + POST + 慢哈希（bcrypt/Argon2）+ 失败锁定/限流 + MFA/验证码 |
> | **SQL 注入 (SQLi)** | 直接拼接 `WHERE user_id = '$id'`（数据与代码未分离）+ 开启报错回显 | 语法边界破坏报 MariaDB 错误；联合查询与自动化检测枚举 `dvwa` 5 张表及 `users` 10 列 | **预处理语句/参数化查询（PDO / `mysqli_prepare`）** + 最小权限账号 + 关闭报错回显 |
> | **ARP 中间人 (ARP MITM)** | ARP 协议**无身份认证**且**无状态覆写缓存** | 42 B `ARP Reply (opcode=2)` 将受害机网关 MAC 改写为测试机 MAC，明文 HTTP 图片被重组 | 静态 ARP + 交换机 **DHCP Snooping / DAI** + VLAN 隔离 + **HTTPS/TLS + HSTS** |
> | **XSS 跨站脚本** | 反射型直接回显；存储型仅做 SQL 转义未做 HTML 编码；DOM 型前端 `document.write` 写 URL 参数 | 三类均触发脚本执行；存储型纯 GET 重载仍持续触发，危害最大 | **按上下文输出编码**（`htmlspecialchars`）+ `textContent` 安全 DOM API + **CSP** + `HttpOnly/Secure/SameSite` |

---

## 一、隔离靶场环境与合规边界

### 1.1 为什么必须使用 DVWA 本地靶场而非真实站点？
1. **合法合规底线**：未经授权对真实网站开展口令探测、SQL 注入或脚本测试违反《网络安全法》《数据安全法》和《刑法》；
2. **风险完全隔离**：隔离虚拟机中的 DVWA 不会干扰真实业务或污染生产数据，且可随时一键重建初始化数据库；
3. **白盒源码对照价值**：DVWA 内置 **Brute Force、Command Injection、CSRF、File Inclusion、File Upload、Insecure CAPTCHA、SQL Injection、SQL Injection (Blind)、XSS (Reflected)、XSS (Stored)** 十个经典模块（新版另增 **XSS (DOM)** 与 **CSP Bypass**），并提供 **`Low` / `Medium` / `High` / `Impossible`** 四档安全级别源码，便于直观对比漏洞代码与安全修复实现。

### 1.2 双虚拟机二层桥接拓扑（`10.77.4.0/24`）

```mermaid
flowchart TB
    GW["宿主网桥网关 lab4br (10.77.4.1/24, MAC 36:0f:e5:93:31:ee)"]
    NAT["NAT 出口 (仅用于 ARP 阶段访问明文 HTTP 测试页)"]
    A["测试机兼本地 DVWA 靶机 lab4-attacker (10.77.4.10/24, MAC 52:54:00:77:04:10)"]
    V["受害主机 lab4-victim (10.77.4.20/24, MAC 52:54:00:77:04:20)"]
    GW --- NAT
    GW ---|"tap4atk"| A
    GW ---|"tap4vic"| V
```

- **靶场部署与最小权限基线**：将 DVWA 部署于 `/var/www/html/DVWA`（属主 `www-data`），在 MariaDB 中建立专用库 `dvwa` 与最小权限账号 `dvwa`（仅授予 `dvwa.*`，禁用 `root`）；初始化后生成 `access_log`、`guestbook`、`payroll`、`security_log`、`users`（含 5 条教学初始用户）共 5 张表，并在 DVWA Security 页面将当前会话 Cookie 切为 `security=low`。
- **本地代理抓包配置要点**：Burp Suite 监听 `127.0.0.1:8080`。因 Firefox 默认绕过本地回环地址代理，必须在代理设置中**清空 `No proxy for`**，并在 `about:config` 中开启 `network.proxy.allow_hijacking_localhost = true`，方能拦截发往 `localhost` 的 HTTP 请求。

---

## 二、认证脆弱性分析：暴力破解（Brute Force）

### 2.1 漏洞成因与源码分析
审计 `brute/source/low.php` 可见四重安全缺失：
1. 表单采用 **HTTP GET** 明文提交 `username` 与 `password`，凭据直接暴露在 URL、代理日志与浏览器历史中；
2. 后端仅做无盐单次 `MD5` 哈希比对；
3. 缺少失败次数锁定、递增延时（Rate Limiting）或图形/行为验证码；
4. 认证成功与失败均返回 HTTP `200 OK`，但页面正文内容存在稳定字节差异，极易被自动化工具判别。

### 2.2 Proxy 与 Intruder 协同测试机理
- **Proxy（拦截分析）**：作为本地代理截获浏览器发出的原始明文 HTTP 登录请求，绕过前端界面直观审视参数位置、请求方法与会话 `Cookie`（`security=low; PHPSESSID=<redacted>`）。
- **Intruder（批量重放与差分判别）**：基于捕获的请求模板，仅锁定 `password` 参数位载入候选字典自动重放。实测 6 条测试请求全部返回状态码 `200`，其中错误口令响应长度稳定在 **4882–4883 字节**，而正确口令（DVWA 默认教学口令）响应页面包含欢迎语与头像，长度升至 **4925 字节**——凭借约 **42–43 字节的稳定长度差**与欢迎语关键词即可定位命中项。

### 2.3 安全加固措施
- 强制 **HTTPS + HTTP POST** 提交凭据，严禁在 URL Query 中携带口令；
- 服务端使用 **加盐慢哈希算法**（`bcrypt` / `Argon2id` / `PBKDF2`）存储口令；
- 部署 **账户失败锁定、指数退避延时、IP 级速率限制、防自动化验证码**与多因素认证（MFA）；
- 统一认证失败提示信息与响应结构，消除可枚举的长度/时间侧信道。

---

## 三、SQL 注入漏洞（SQL Injection）

### 3.1 根本成因：代码与数据未分离
审计 `sqli/source/low.php` 可知，后端将用户可控输入 `$_REQUEST['id']` 未经校验或参数化直接拼入 SQL 语句：

```php
// 存在漏洞的拼接写法（切勿在生产环境使用）
$query = "SELECT first_name, last_name FROM users WHERE user_id = '$id';";
```

当外部输入包含单引号 `'`、注释符（`#` / `-- `）或 SQL 关键字时，数据库解析器将其误当作 SQL 语法结构执行；同时实验环境开启 `display_errors = On`，导致 MariaDB 语法异常直接回显至页面，暴露了闭合字符与后端数据库类型。

### 3.2 手动验证与自动化检测观测
1. **手动验证逻辑四阶段**：
   - **语法边界探针**：输入单引号破坏字符串字面量边界，页面回显 MariaDB 语法错误（`near ''1''' at line 1`），证实输入直接影响了 SQL 语法树；
   - **联合查询指纹提取**：闭合原引号并利用 `UNION SELECT`（匹配原查询的 2 列输出）配合 `#` 注释尾部，提取当前数据库名（`dvwa`）与连接账户（`dvwa@localhost`）；
   - **元数据表结构枚举**：查询标准元数据视图 `information_schema.tables`（限定 `table_schema='dvwa'`）获取全部 5 张表；
   - **字段名枚举**：查询 `information_schema.columns`（限定 `table_name='users'`）列出 `users` 表 10 个字段（含 `user_id`、`user`、`password` 等）。
2. **自动化检测工具（`sqlmap`）观测结论**：
   - 需携带有效认证会话 `Cookie`（`security=low; PHPSESSID=<redacted>`）以通过登录态检查；
   - 工具自动识别出 GET 参数 `id` 同时存在**布尔盲注、报错注入、时间盲注与 2 列 UNION 注入**四种注入面，并导出 `users` 表 5 条记录（因表内采用无盐 MD5 弱口令，4 条弱摘要被内置字典瞬间还原）；
   - **最小权限验证**：因部署时创建了仅授权 `dvwa.*` 的专用账号，枚举数据库时仅暴露 `dvwa` 与 `information_schema`，未暴露 `mysql` 系统库——印证了**数据库最小权限原则能有效收窄攻破后的爆炸半径**。

### 3.3 工程级安全修复方案

> [!tip] 彻底根治 SQL 注入的核心：预处理语句 + 参数化查询
> 预处理（Prepared Statement）使数据库先编译 SQL 语法模板，再将用户输入作为纯数据绑定，输入中的引号与关键字永远不会被解释为 SQL 指令。

```php
// 安全修复示例：使用 PHP PDO 预处理参数化查询（并做整型校验）
$id = filter_input(INPUT_GET, 'id', FILTER_VALIDATE_INT);
if ($id === false || $id === null) {
    http_response_code(400);
    exit('Invalid ID');
}
$stmt = $pdo->prepare('SELECT first_name, last_name FROM users WHERE user_id = :id');
$stmt->execute([':id' => $id]);
$rows = $stmt->fetchAll(PDO::FETCH_ASSOC);
```

完整纵深防线还应包括：
- 优先使用 **ORM 安全查询接口**；对无法参数化的动态表名/排序字段实行**严格白名单校验**；
- 生产环境务必关闭 `display_errors`，采用统一安全错误页与后端审计日志；
- 为应用分配最小权限专用数据库账号，并在边界配合 WAF 检测异常查询特征。

---

## 四、链路层协议缺陷：ARP 欺骗与中间人风险

### 4.1 ARP 协议的两大固有缺陷
地址解析协议（ARP）负责将局域网 IPv4 地址解析为以太网 MAC 地址，各主机本地缓存约 20 分钟。ARP 设计于早期信任局域网环境，存在两项致命缺陷：
1. **缺乏身份认证**：接收方无法核验 ARP 报文中声明的 `IP ↔ MAC` 映射是否真实；
2. **无状态缓存更新**：主机无需检查自己是否曾发出过对应 `ARP Request`，只要收到伪造的 `ARP Reply` 就会直接覆写本地 ARP 缓存表。

### 4.2 双向中间人路径与 Wireshark 协议字段解析

当同一二层广播域内的测试主机同时向受害机冒充网关、向网关冒充受害机，并开启内核路由转发（`net.ipv4.ip_forward = 1`）时，双向流量将在不中断连通性的前提下经测试机中转：

| 以太网 / ARP 协议字段 | 方向一（发往受害机） | 方向二（发往网关） | 机理说明 |
| :--- | :--- | :--- | :--- |
| **帧长 / EtherType** | `42 B` / `0x0806 (ARP)` | `42 B` / `0x0806 (ARP)` | 14 B 以太网帧头 + 28 B ARP 载荷（硬件类型 `0x0001`，协议 `0x0800`） |
| **eth.src $\to$ eth.dst** | `52:54:00:77:04:10` $\to$ `52:54:00:77:04:20` | `52:54:00:77:04:10` $\to$ `36:0f:e5:93:31:ee` | 单播定向投递伪造应答（约每 2 秒一轮） |
| **arp.opcode** | **`2`（ARP Reply）** | **`2`（ARP Reply）** | 无前置请求的应答，利用无状态缺陷强行刷新对端缓存 |
| **Sender MAC / IP** | `52:54:00:77:04:10` / **`10.77.4.1`** | `52:54:00:77:04:10` / **`10.77.4.20`** | 分别冒充网关与受害机，劫持双向转发路径 |

- **实测观测**：攻击前受害机 `arp -a` 中网关 `10.77.4.1` 指向真实网桥 MAC `36:0f:e5:93:31:ee`；欺骗生效后被覆写为测试机 MAC `52:54:00:77:04:10`（`REACHABLE`），Wireshark 同时提示 `duplicate use of 10.77.4.20` 冲突告警。
- **明文 HTTP 风险实证**：受害机访问未加密 HTTP 测试页时，中转节点可完整观测明文 `GET` 请求并通过 `driftnet` 从转发流中重组网页图片（排查发现未钳制 TCPMSS 会引发大量 IPv4 分片，且现代浏览器默认开启 HTTPS-first 与本地缓存；在测试环境网桥配置 TCPMSS 钳制并验证纯明文 HTTP 后现象清晰复现）。实验结束后恢复两端正常 ARP 映射。

### 4.3 局域网 ARP 欺骗的多层防御
1. **交换机接入层（最核心）**：启用 **DHCP Snooping** 建立可信 `IP–MAC–端口` 绑定表，叠加 **动态 ARP 检测（DAI, Dynamic ARP Inspection）** 自动校验并丢弃非法 ARP 报文，并配合端口安全与 VLAN 隔离缩小广播域；
2. **主机层**：在关键服务器与网关上配置**静态 ARP 绑定**（`arp -s` / `ip neigh replace ... nud permanent`）；
3. **应用传输层（端到端兜底）**：全面启用 **HTTPS / TLS（配合 HSTS 防止降级）**、SSH 等加密传输协议——即使链路层发生流量劫持，攻击者也无法窃听或静默篡改加密载荷；
4. **监控审计层**：部署 IDS/ARPWatch 监测异常 `IP–MAC` 变动与冲突告警。

---

## 五、跨站脚本漏洞（XSS：反射型、存储型与 DOM 型）

### 5.1 三类 XSS 的源码根因与深度对比

XSS 的本质是==不可信外部输入未经有效过滤与上下文转义，直接进入 HTML 文档或前端 DOM 结构，被浏览器当作可信脚本执行==，进而引发 Cookie/会话窃取、页面篡改、恶意操作代发或钓鱼挂马。

| 对比维度 | 反射型 XSS（Reflected） | 存储型 XSS（Stored） | DOM 型 XSS（DOM-based） |
| :--- | :--- | :--- | :--- |
| **持久化特征** | 非持久化，不存入服务端 | **持久化**，写入后台数据库或文件 | 非持久化，驻留在客户端 URL / Hash / Storage |
| **服务端参与度** | 接收参数并直接拼接回显至响应 | 先入库保存，后续所有访问渲染时输出 | 服务端原始响应可完全不含载荷，纯由前端 JS 触发 |
| **DVWA 源码根因** | `xss_r/source/low.php` 直接拼接 `'<pre>Hello ' . $_GET['name'] . '</pre>'` | `xss_s/source/low.php` 仅用 `mysqli_real_escape_string` 防 SQL 注入，**未对 HTML 特殊字符编码** | `xss_d/index.php` 前端直接从 `document.location.href` 截取 `default=`，经 `decodeURI` 后写入 `document.write("<option ...>")` |
| **触发方式与危害** | 需诱导用户点击特制链接，影响单次点击者 | 无需诱导链接，**所有浏览该页面的访客自动触发，危害最大** | 取决于前端不安全 DOM 汇聚点（Sink），**可绕过服务端 WAF/过滤** |
| **本实验观测特征** | 直接提交与代理改包均触发弹窗；改包后地址栏仍显示初始参数，须结合 Apache 日志与弹窗双重确认 | 首次提交、F5 刷新及**纯 GET 重载留言页**均持续自动弹窗 | 修改 URL 的 `default` 参数加载即触发前端 DOM 写入执行 |

> [!warning] 实验常见误区警示
> 1. **SQL 转义 $\neq$ XSS 防护**：存储型 XSS 源码证明，只调用 `mysqli_real_escape_string()` 仅能防止 SQL 语法闭合，无法阻止 `<script>` 等 HTML/JS 标签原样落库并在浏览器渲染执行——**不同输出上下文（SQL vs. HTML vs. JS vs. URL）必须使用各自对应的防护机制**！
> 2. **排查细节**：部分教程中偶发笔误（如遗漏函数名或闭合标签误写反斜杠 `<\script>`）会导致浏览器不执行脚本；排障时应先抓包检查服务端返回原始 HTML 与浏览器控制台报错。

### 5.2 Web 开发全面防御 XSS 的四道防线
1. **按输出上下文严格编码（核心原则）**：
   - HTML 正文使用 `htmlspecialchars($str, ENT_QUOTES | ENT_SUBSTITUTE, 'UTF-8')` 将 `<`、`>`、`&`、`"`、`'` 转为 HTML 实体；
   - HTML 属性、JavaScript 字符串、CSS 与 URL 参数分别采用对应上下文的专用编码函数，禁止混用。
2. **使用安全 DOM API 与现代前端框架**：
   - 前端坚决避免将不可信数据传入 `document.write()`、`innerHTML`、`outerHTML`、`eval()`、`new Function()` 等危险 Sink；
   - 优先使用 `textContent` / `innerText` 或 React/Vue 等默认自动转义模板，确需渲染富文本时必须经过 **DOMPurify** 等白名单消毒器清洗脚本与事件属性（如 `onerror`、`onload`）。
3. **部署内容安全策略（CSP, Content-Security-Policy）**：
   - 通过 HTTP 响应头（如 `Content-Security-Policy: default-src 'self'; script-src 'self' 'nonce-<random>'; object-src 'none'`）严格限制脚本加载源并禁用内联脚本与 `eval`，即使存在漏网注入点也能大幅阻断执行。
4. **纵深加固会话 Cookie**：
   - 为身份会话 Cookie 强制设置 **`HttpOnly`**（禁止 `document.cookie` 读取，大幅降低 XSS 窃取会话风险）、**`Secure`**（仅 HTTPS 传输）与 **`SameSite=Lax/Strict`**（同步缓解 CSRF 风险）。
