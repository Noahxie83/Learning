---
title: "实验3 加解密（AES与RSA）与TLS抓包分析"
date: '2026-11-22'
date_source: 原始资料日期
subject: 计算机基础
note_type: 实验笔记
course: 网络与信息安全
tags:
  - 领域/计算机基础
  - 类型/实验笔记
  - 课程/网络与信息安全
aliases:
  - 实验3 AES与RSA加解密与TLS分析
  - 对称非对称加密与TLS抓包
cssclasses:
  - learning-note
  - subject-cs
  - learning-study
---

# 实验3 加解密（AES与RSA）与TLS抓包分析

%% learning-vault-navigation:v1 %%
> [!abstract]- 笔记导航
> 目录：[[CS Learning/网络与信息安全/网络与信息安全导航|网络与信息安全导航]]
> 上一篇：[[CS Learning/网络与信息安全/实验2 DDoS攻击原理与防御分析|实验2 DDoS攻击原理与防御分析]] · 下一篇：[[CS Learning/网络与信息安全/实验4 Web安全攻防实验|实验4 Web安全攻防实验]]

> [!abstract] 实验目标与核心结论
> 本实验在 WSL2（Ubuntu 26.04.1 LTS，Python 3.14.4、OpenSSL 3.5.5、`pycryptodome` 4.5.0、`cryptography` 46.0.5）与 Windows 11（Wireshark 4.6.10 + Npcap 1.10.7）环境下，系统验证了 **AES-CBC 对称加解密（随机 IV 与固定 IV 对照）**、**RSA-2048 非对称加解密与 SHA-256 数字签名/篡改检测**，以及 **HTTPS / TLS 1.3 握手抓包分析**。实测清晰界定了现代 TLS 1.3 加密流量的可见元数据边界与加密保护内容边界。

> [!tip]- 核心要点速查
> | 实验模块 | 核心算法 / 协议 | 关键实测结论与安全要点 |
> | :--- | :--- | :--- |
> | **AES-CBC 对称加密** | AES-128-CBC + PKCS#7 填充 + 16 B 随机 IV | 19 B 明文填充至 32 B，拼接 16 B IV 共 48 B（96 个 hex 字符）；随机 IV 使同明文密文不同，固定 IV 会暴露相同明文前缀 |
> | **RSA-2048 加解密** | RSA-2048 + PKCS#1 v1.5（生产推荐 OAEP） | 私钥 PEM 1674 B（PKCS#1），公钥 PEM 450 B（SPKI）；密文 256 B（Base64 为 344 字符） |
> | **数字签名与验签** | SHA-256 摘要 + RSA-2048 私钥签名 / 公钥验签 | 签名文件 `sign.txt` 固定 344 B（Base64）；验签成功返回 `None`，篡改 1 字节即抛出 `ValueError: Invalid signature` |
> | **TLS 1.3 抓包分析** | TLS 1.3 (`0x0304`) + `TLS_AES_128_GCM_SHA256` + `X25519MLKEM768` | 1-RTT 握手，仅 `ClientHello`/`ServerHello` 明文可见，证书链与后续握手均加密显示为 `Application Data` |
> | **流量可见性边界** | TCP/IP 五元组、SNI、ALPN、时序长度 vs. HTTP 载荷 | HTTP 请求行/头/Cookie/响应体全加密，但五元组、SNI（未启用 ECH 时）、ALPN 与报文长度/时序仍暴露元数据 |

---

## 一、现代密码学基础回顾与算法选型

1. **对称加密**：加解密共用同一密钥，性能极高，适合大块业务数据加密。DES、3DES、RC4、Blowfish 因密钥过短或存在已知破译，在 OpenSSL 3.x 中默认归入 `legacy` provider 禁用；现行标准为 **AES（128/192/256 位）** 与 **ChaCha20**，常用工作模式为 **CBC** 与带认证的 **GCM（AEAD）**。
2. **非对称加密**：使用公钥/私钥对，遵循「==公钥加密、私钥解密；私钥签名、公钥验签==」。现行标准要求 **RSA $\ge 2048$ 位**（OpenSSL 3.x 安全级别 $\ge 2$ 时拒绝 1024 位密钥）或 **椭圆曲线密码（ECC）**。
3. **散列函数**：将任意长度消息映射为定长摘要，用于完整性校验与数字签名。MD5 与 SHA-1（2017 年 SHAttered 碰撞攻击）均已不安全，现行标准为 **SHA-2 系列（SHA-256 / 384 / 512）**。

> [!warning] Python 密码库避坑：`pycryptodome` vs. `pycrypto`
> 严禁安装早已停止维护（2013 年后停更）且存在未修复漏洞的 `pycrypto`：它与 `pycryptodome` 共享顶层导入名 `Crypto`，混装会导致模块覆盖和编译失败。本实验统一使用 `pycryptodome`（`import Crypto`）与 `cryptography`。

---

## 二、AES-CBC 对称加解密与随机 IV 对照实验

### 2.1 AES-CBC 三大工程要点
1. **每次加密必须使用独立随机 IV**：按 CBC 链式原理，首块明文先与 IV 异或再加密，后续块与前一块密文异或。若复用固定 IV，在同密钥下相同的明文（及相同的完整明文分组前缀）必然生成相同的密文分组前缀，暴露消息重复性与前缀结构（虽不能直接还原明文，但破坏语义安全性）。
2. **必须使用标准 PKCS#7 填充**：自定义零填充（`\0`）无法区分原始数据尾部真实存在的 `\0` 字节，去填充时极易误删有效数据；标准 PKCS#7 以填充字节数作为填充值，无歧义还原。
3. **IV 随密文打包传输**：IV 无需保密（只需不可预测且不复用），通常拼接在密文头部一并传输；解密方先截取前 16 字节作为 IV，再解密剩余密文并去填充。

### 2.2 完整 Python 实现（`aes_demo.py`）

```python
# -*- coding: utf-8 -*-
"""
AES-CBC 对称加解密演示（基于 pycryptodome）
实现要点：
1. 每次加密随机生成 16 字节 IV，与密文打包后 hex 编码返回；
2. 使用标准 PKCS#7 填充；
3. 解密时从头部拆出 16 字节 IV，再解密并去填充。
"""
from binascii import a2b_hex, b2a_hex
from Crypto.Cipher import AES
from Crypto.Random import get_random_bytes
from Crypto.Util.Padding import pad, unpad


def encrypt(text: str, key: str) -> bytes:
    """AES-CBC 加密：随机 IV + PKCS#7 填充，返回 hex(IV + 密文)。"""
    key_bytes = key.encode("utf-8")
    iv = get_random_bytes(16)
    cipher = AES.new(key_bytes, AES.MODE_CBC, iv)
    cipher_text = cipher.encrypt(pad(text.encode("utf-8"), 16))
    return b2a_hex(iv + cipher_text)


def decrypt(data: bytes, key: str) -> str:
    """AES-CBC 解密：拆分 16 字节 IV 与密文，PKCS#7 去填充。"""
    key_bytes = key.encode("utf-8")
    raw = a2b_hex(data)
    iv, cipher_text = raw[:16], raw[16:]
    cipher = AES.new(key_bytes, AES.MODE_CBC, iv)
    return unpad(cipher.decrypt(cipher_text), 16).decode("utf-8")


if __name__ == "__main__":
    msg = "I am so handsome..."
    demo_key = "0123456789101112"  # 16 字节教学示例密钥（生产环境须使用安全随机密钥）
    e1 = encrypt(msg, demo_key)
    e2 = encrypt(msg, demo_key)
    plain = decrypt(e1, demo_key)

    print("原文:", msg)
    print("两次密文是否相同:", e1 == e2)  # False
    print("密文 hex 总长度:", len(e1.decode("ascii")))  # 96 字符 = 48 字节
    print("解密是否等于原文:", plain == msg)  # True
```

### 2.3 随机 IV vs. 固定 IV 实测对照

| 对照条件 | 明文长度与填充后长度 | 输出组成与总长度 | 连续加密两次是否相同 | 安全含义 |
| :--- | :--- | :--- | :---: | :--- |
| **随机 IV**（`get_random_bytes(16)`） | 19 B $\xrightarrow{\text{PKCS\#7}}$ 32 B（2 块） | 16 B IV + 32 B 密文 = **48 B（96 hex 字符）** | `False` | 同一明文每次密文完全不同，隐藏明文重复特征 |
| **固定 IV**（`b'0' * 16`，独立对照副本） | 19 B $\xrightarrow{\text{PKCS\#7}}$ 32 B（2 块） | 前 32 hex 字符恒为 `30...30`，后 64 字符完全一致 | `True` | 暴露相同明文及相同明文前缀，易遭比对与统计分析 |

---

## 三、RSA-2048 加解密与 SHA-256 数字签名实验

### 3.1 密钥规范与填充说明
- 使用 `RSA.generate(2048)` 生成 2048 位密钥对，OpenSSL 验证输出 `Private-Key: (2048 bit, 2 primes)`：
  - 私钥文件 `master-private.pem`：**1674 字节**（PKCS#1 格式，`-----BEGIN RSA PRIVATE KEY-----`）；
  - 公钥文件 `master-public.pem`：**450 字节**（SubjectPublicKeyInfo 格式，`-----BEGIN PUBLIC KEY-----`）。
- 教学示例采用 `PKCS1_v1_5` 填充（2048 位模长对应 256 字节原始密文/签名，经 Base64 编码后固定为 **344 字符/字节**）；**生产环境加密应采用 OAEP 填充**（`openssl pkeyutl -encrypt -pkeyopt rsa_padding_mode:oaep`），签名推荐使用 RSA-PSS。
- **验签密钥权限边界**：尽管 RSA 私钥文件中包含公钥成分、用私钥对象也能在技术上完成验签，但工程规范==必须从独立公钥文件 `master-public.pem` 加载公钥验签==，以严格贯彻职责分离。

### 3.2 完整 Python 实现（`rsa_demo.py`）

```python
# -*- coding: utf-8 -*-
"""
RSA-2048 加解密与 SHA-256 数字签名演示（基于 pycryptodome）
1. 生成 2048 位密钥对并导出 PEM；
2. 公钥加密、私钥解密（教学用 PKCS#1 v1.5，生产推荐 OAEP）；
3. SHA-256 摘要 + 私钥签名，公钥验签；
4. 消息篡改 1 字节后的验签拒绝演示。
"""
import base64
from Crypto.Cipher import PKCS1_v1_5
from Crypto.Hash import SHA256
from Crypto.PublicKey import RSA
from Crypto.Signature import pkcs1_15

# 1. 生成 2048 位 RSA 密钥对
rsa_key = RSA.generate(2048)
with open("master-private.pem", "wb") as f:
    f.write(rsa_key.export_key())
with open("master-public.pem", "wb") as f:
    f.write(rsa_key.publickey().export_key())

# 2. 公钥加密、私钥解密
message = b"hello, this is a plain text"
with open("master-public.pem", "rb") as f:
    pub_key = RSA.import_key(f.read())
cipher_b64 = base64.b64encode(PKCS1_v1_5.new(pub_key).encrypt(message))
print("[2] 加密后 Base64 长度:", len(cipher_b64), "字节")  # 344

with open("master-private.pem", "rb") as f:
    priv_key = RSA.import_key(f.read())
sentinel = b"decrypt_failed"
recovered = PKCS1_v1_5.new(priv_key).decrypt(base64.b64decode(cipher_b64), sentinel)
print("[2] 解密还原明文:", recovered)

# 3. SHA-256 摘要 + 私钥签名 + 公钥验签
msg = b"This is a test message"
sig_b64 = base64.b64encode(pkcs1_15.new(priv_key).sign(SHA256.new(msg)))
with open("sign.txt", "wb") as f:
    f.write(sig_b64)

verifier = pkcs1_15.new(pub_key)  # 必须使用公钥对象验签
# pkcs1_15.verify() 校验通过无返回值（返回 None），失败抛出 ValueError
print("[3] 正常验签输出:", verifier.verify(SHA256.new(msg), base64.b64decode(sig_b64)))

# 4. 篡改检测（在原文末尾追加 '!'）
try:
    verifier.verify(SHA256.new(msg + b"!"), base64.b64decode(sig_b64))
    print("[4] 异常：篡改未被发现")
except ValueError as exc:
    print("[4] 篡改已被正确拒绝:", type(exc).__name__, "-", exc)
```

### 3.3 实测验证结果与工程排查
- **加解密闭环**：256 字节 RSA-2048 密文（Base64 长度 344）经私钥成功还原 `b'hello, this is a plain text'`。
- **签名与篡改检测**：`sign.txt` 为 344 字节；对原消息验签返回 `None`（校验通过）；将消息篡改为 `msg + b'!'` 后，立即捕获 `ValueError: Invalid signature`，验证了 SHA-256 + 非对称签名对数据完整性和来源真实性的强约束。
- **辅助核验命令**：
  - 查密钥强度：`openssl pkey -in master-private.pem -text -noout | grep Private-Key`
  - 算公钥 DER 指纹：`openssl pkey -in master-private.pem -pubout -outform DER | sha256sum`
- **单轮测试锁定经验**：因每次运行脚本都会重新随机生成密钥对与签名，实验归档阶段应锁定同一批次生成的密钥与签名文件，避免重复运行导致公钥指纹与签名哈希失配。

---

## 四、HTTPS / TLS 1.3 抓包与协议分析

### 4.1 抓包方法与 QUIC 避让
使用 Chrome 无痕窗口并显式**禁用 QUIC（HTTP/3 over UDP）**以强制走标准 TCP/TLS 443 通道，访问 `https://example.com`（目的地址 `172.66.147.243:443`，客户端出口已脱敏为 `<client-ip>:10494`），导出单流抓包（规范化为 `tcp.stream == 0`，共 **30 帧**）。

常用 Wireshark 显示过滤器：
- 定位 `ClientHello`：`tls.handshake.type == 1 && tls.handshake.extensions_server_name == "example.com"`
- 定位 `ServerHello`：`tls.handshake.type == 2 && tcp.stream == 0`
- 追踪整条会话流：`tcp.stream == 0`（右键 `Follow -> TCP Stream`）

### 4.2 TLS 1.2 与 TLS 1.3 握手协议深度对比

```mermaid
sequenceDiagram
    participant C as "客户端 (Chrome 无痕 / 禁用 QUIC)"
    participant S as "服务端 (example.com :443)"
    Note over C,S: "TCP 三次握手 (SYN → SYN-ACK 实测间隔 162.8 ms)"
    C->>S: "Frame 5: ClientHello [明文] (Random, SNI=example.com, ALPN=h2/http1.1, supported_versions=TLS 1.3/1.2, key_share=X25519MLKEM768 & x25519)"
    S->>C: "Frame 8: ServerHello [明文] (Random, Cipher=TLS_AES_128_GCM_SHA256, supported_versions=0x0304, key_share=X25519MLKEM768)"
    Note over C,S: "双方立即派生握手流量密钥，加密边界前移"
    S->>C: "Frame 11: Application Data [握手密文，3043 B TLS 记录 / 3 段 TCP 重组 3048 B] (EncryptedExtensions + Certificate + CertificateVerify + Finished)"
    C->>S: "Finished [密文] + 加密 HTTP 请求 [Application Data]"
    S->>C: "加密 HTTP 响应 [Application Data]"
```

| 对比维度 | TLS 1.2（实测对照 `www.baidu.com`） | TLS 1.3（RFC 8446 / 实测 `example.com`） |
| :--- | :--- | :--- |
| **完整握手往返** | 通常 **2-RTT** | 通常 **1-RTT**（Frame 5 $\to$ Frame 8 即完成参数协商） |
| **明文握手报文** | `ClientHello`、`ServerHello`、`Certificate`、`Server/Client Key Exchange` 明文可见；`Finished` 已加密 | **仅 `ClientHello` 与 `ServerHello` 明文可见**，后续握手消息全部受握手流量密钥加密 |
| **密钥交换机制** | 支持 RSA 密钥传输或 ECDHE（需单独发送 Key Exchange 报文） | 在 `ClientHello`/`ServerHello` 的 `key_share` 扩展中首轮交换；本实测协商**后量子混合组 `X25519MLKEM768 (4588)`**（客户端提供 1216 B，服务端提供 1120 B，同时附带 `x25519` 32 B 及 GREASE 占位） |
| **服务端证书可见性** | 完整握手中 `Certificate` 明文可见 | 加密位于 `EncryptedExtensions` 之后，无密钥日志时 `tls.handshake.type == 11` 为 **0**，Wireshark 显示为 `Application Data` 且无法展开证书 |
| **版本协商字段** | 直接由 `ServerHello` 版本字段确认 | 由 `supported_versions` 扩展确认为 **`0x0304`（TLS 1.3）**；记录层 `legacy_version` 保持 `0x0303` 兼容占位 |
| **密码套件结构** | 捆绑密钥交换、认证、对称加密与哈希 | 仅指定 AEAD 加密与哈希（实测选定 `TLS_AES_128_GCM_SHA256 (0x1301)`），密钥交换组由 `key_share` 独立协商 |

### 4.3 关键口径澄清：物理帧长总和 vs. Follow TCP Stream 载荷长度
在 `tcp.stream == 0` 的统计中，全流 30 帧物理帧总长（`frame.len` 累加）为 **11,620 字节**，而 `Follow TCP Stream` 显示的对话总长度为 **9,712 字节**（客户端发 2,702 B + 服务端发 7,010 B）。二者差异源于协议栈封装分层：
- **11,620 字节**：包含以太网帧头、IPv4 首部（20 B）与 TCP 首部（20–32 B）在内的全部 Wire 物理字节；
- **9,712 字节**：剥离所有链路/网络/传输层首部后重组出的纯 TCP 有效载荷（含 TLS 记录头与密文）。
同理，Frame 11 显示 TLS 记录载荷长 **3,043 字节**，计入 5 字节 TLS 记录头后正好等于 3 段 TCP 分片重组载荷 **3,048 字节**（`#8(219) + #9(1440) + #11(1389)`）。

### 4.4 HTTPS 加密流量的可见性边界与流量分析意义

| 分类 | 具体可见 / 不可见内容 | 对安全防护与流量分析的意义 |
| :--- | :--- | :--- |
| **明文可见（元数据层）** | ① TCP/IP 五元组与 TCP 控制选项（如 SYN 帧 MSS 1440、窗口扩大 256 倍、SACK）；<br>② 时空统计特征（时间戳、SYN→SYN-ACK 握手时延 162.8 ms、帧长与双向字节量）；<br>③ `ClientHello`/`ServerHello` 握手参数（32 B 双方 `Random`、**SNI `example.com`**、**ALPN `h2, http/1.1`**、密码套件与 `key_share` 组） | 外部观察者虽无法解密内容，但仍可凭五元组、SNI、ALPN、包长分布与交互节拍识别访问站点、协议倾向与会话规模，用于域名审计或流量指纹分析 |
| **加密保护（不可见）** | ① 全部 HTTP 请求行（方法、URI 路径）、请求头（`Cookie`、`Authorization`、`User-Agent`、`Referer`）、POST 表单/JSON 与响应正文；<br>② TLS 1.3 `EncryptedExtensions`、**服务端证书链 `Certificate`**、`CertificateVerify` 与 `Finished` | AEAD 加密（如 AES-128-GCM）强力阻断明文窃听、凭据窃取与中间人篡改；证书加密进一步保护了多租户站点的证书隐私 |

> [!info] 迈向更深层元数据防护：ECH（Encrypted Client Hello, RFC 9849）
> 本次抓包中尽管外层 `ClientHello` 已携带 `encrypted_client_hello` 扩展，但外层 SNI 仍明文可见 `example.com`（单凭抓包无法断定服务端是否接受 ECH）。可见彻底隐藏访问目标域名仍依赖于 DNS 预分发公钥与客户端/服务端的全链路 ECH 协同部署。
