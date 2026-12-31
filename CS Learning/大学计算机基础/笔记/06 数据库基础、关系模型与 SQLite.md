---
title: "06 数据库基础、关系模型与 SQLite"
date: '2025-12-25'
date_source: 原始资料日期
subject: 计算机基础
note_type: 课程笔记
course: 大学计算机基础
tags:
  - 领域/计算机基础
  - 类型/课程笔记
  - 课程/大学计算机基础
aliases:
  - 数据库基础、关系模型与SQLite
  - 关系数据库SQL与sqlite3
cssclasses:
  - learning-note
  - subject-cs
  - learning-study
---

# 06 数据库基础、关系模型与 SQLite

%% learning-vault-navigation:v1 %%
> [!abstract]- 笔记导航
> 目录：[[CS Learning/大学计算机基础/大学计算机基础导航|大学计算机基础导航]]
> 上一篇：[[CS Learning/大学计算机基础/笔记/05 数据分析基础（NumPy、Matplotlib、Pandas）与机器学习入门|05 数据分析基础（NumPy、Matplotlib、Pandas）与机器学习入门]] · 下一篇：[[CS Learning/大学计算机基础/笔记/07 大学计算机基础期末总复习要点|07 大学计算机基础核心总复习要点]]

> [!abstract] 本节定位与核心脉络
> 本节对应教材第 7 章《信息存储与计算》全部 6 讲数据库课件（01 数据管理发展、02 基本概念、03 关系型数据库、04 非关系型数据库、05 SQL 语言、06 SQLite）及第 19 讲《Python 连接数据库应用》。内容覆盖数据管理四阶段与大数据 4V 特征、三层数据模型与 E-R 图、关系模型术语与==三大完整性约束==、NoSQL 四大存储模型、SQL 标准 DDL/DML/查询/多表连接/分组聚合语法，以及 **SQLite 命令行点命令**与 **Python `sqlite3` 七步编程规范**。

> [!tip]- 本节核心概念与 SQL 速查
> | 模块 | 核心内容 | 高频考点 |
> | :--- | :--- | :--- |
> | **数据管理四阶段** | 人工管理 → 文件系统 → ==数据库系统（DBMS）== → 大数据管理 | 数据库阶段特点：数据结构化、冗余度低、共享性高、独立性高 |
> | **三层数据模型** | 概念模型（E-R 图）→ 逻辑模型（层次/网状/关系）→ 物理模型 | E-R 图：==矩形=实体，椭圆=属性，菱形=联系==（1:1 / 1:N / M:N） |
> | **三大完整性** | 实体完整性（主键）、参照完整性（外键）、用户定义完整性（CHECK） | 主键==唯一且非空==；外键在从表，引用主表主键 |
> | **NoSQL 四模型** | 键值（Key-Value）、列存储（HBase）、文档、图形 | NoSQL = ==Not Only SQL==，无固定表结构，通常不做 JOIN |
> | **SQL 四大分类** | DDL（CREATE/ALTER/DROP）、DML（INSERT/DELETE/UPDATE）、查询（SELECT）、DCL（GRANT/REVOKE） | SQL 关键字==不区分大小写==；SQLite 点命令（`.tables`）==区分大小写== |
> | **`sqlite3` 流程** | `connect()` → `cursor()` → `execute()` → ==`commit()`== → `close()` | 写操作忘记 `conn.commit()` 不会落盘；外键约束需 `PRAGMA FOREIGN_KEYS=ON;` |

---

## 一、数据管理技术发展与数据库核心概念

### 1. 数据管理发展的四个阶段

| 发展阶段 | 核心特征 | 优势与局限 |
| :--- | :--- | :--- |
| **1. 人工管理阶段** | 数据与程序紧密绑定、一一对应，不独立保存 | 彼此孤立、无法共享、缺乏逻辑独立性、存在大量冗余 |
| **2. 文件系统阶段** | 程序与数据分开存储在数据文件中，由 OS 文件系统管理 | 数据可长期保存并具一定共享与独立性；但文件间联系松散，仍有==冗余和不一致== |
| **3. 数据库系统阶段** | 引入专门的==数据库管理系统（DBMS）==按统一数据模型组织 | 数据结构化、统一管理、共享性高、冗余度低、==数据独立性高==（存储结构变不影响程序） |
| **4. 大数据管理阶段** | 数据仓库（面向主题/集成/随时间变化，支持决策）、数据挖掘、大数据平台 | 面对海量非结构化/半结构化数据，具备 ==4V 特征== |

> [!info] 大数据的 4V 特征与云存储/云计算补充
> - **4V 特征**：**Volume**（体量巨大，TB $\to$ PB $\to$ EB）、**Variety**（类型复杂，结构化/半结构化/非结构化并存）、**Velocity**（处理速度快，讲求时效）、**Value**（价值密度低，需海量聚合挖掘）。
> - **云计算三类服务模式**：**IaaS**（基础设施即服务，租用算力/存储主机）、**PaaS**（平台即服务，提供开发运行环境）、**SaaS**（软件即服务，直接在线使用软件）；部署分公有云、私有云、混合云。
> - **云存储分层**：存储层 → 基础管理层 → 应用接口层 → 访问层（分布式文件系统 HDFS、面向列存储的 HBase）。

### 2. DB、DBMS、DBS 与三层数据模型

- **数据库（DB）**：长期存储在计算机内、有组织、可共享的数据集合。
- **数据库管理系统（DBMS）**：用于建立、使用和维护数据库的大型==系统软件==，核心功能包括：**数据定义、数据操纵、数据库建立与维护、运行控制**（安全、完整、并发与恢复）。
- **数据库系统（DBS）**：由数据库、DBMS、应用程序与数据库管理员等构成的完整系统。
- **按应用抽象层次划分的三类数据模型**：
  1. **概念模型（面向现实世界）**：抽象描述实体及其联系，最常用 **E-R 图（实体-联系图）**：
     - 图形规范：==矩形表示实体，椭圆表示属性（主键属性下划线），菱形表示联系==，连线标注联系基数：
       - **一对一（1:1）**：如 学校 $\leftrightarrow$ 校长；
       - **一对多（1:N）**：如 班级 $\leftrightarrow$ 学生；
       - **多对多（M:N）**：如 学生 $\leftrightarrow$ 课程（联系“选课”本身可带属性“成绩”）。
  2. **逻辑模型（面向 DBMS 数据组织）**：
     - **层次模型**（树形结构，表示 1:N 联系，现较少使用）；
     - **网状模型**（图形结构，表示 M:N 联系，现较少使用）；
     - **关系模型**（==二维表格==，操作对象与结果均为二维表，当今主流）。
  3. **物理模型（面向存储介质）**：描述数据在磁盘上的存放顺序、索引与文件分布，同时受 DBMS、操作系统和硬件影响。

```mermaid
flowchart LR
    ER["概念模型 (E-R 图: 实体/属性/联系)"] -->|"逻辑设计映射"| LOG["逻辑模型 (关系模型二维表)"]
    LOG -->|"物理存储实现"| PHY["物理模型 (页/索引/文件布局)"]
```

---

## 二、关系型数据库与非关系型数据库（NoSQL）

### 1. 关系模型核心术语与五大性质

关系模型把复杂数据结构归结为简单的二元关系（二维表格），典型关系模式记为：`学生表(学号, 姓名, 性别, 年龄)`。

| 关系理论术语 | 二维表通俗对应 | 含义说明 |
| :--- | :--- | :--- |
| **关系（Relation）** | 二维表 | 一张完整的数据表 |
| **元组（Tuple）** | 行 / 记录 | 表中一条完整的数据实体 |
| **属性（Attribute）** | 列 / 字段 | 实体的某一特征（列名即字段名） |
| **分量** | 单元格取值（字段值） | 某条记录在某字段上的具体值 |
| **域（Domain）** | 取值范围 | 某属性允许取值的集合（如性别域 `{男, 女}`） |
| **表结构 / 关系模式** | 表头定义 | 表中所有字段名、数据类型及约束的集合 |

- **关系（规范二维表）的五大特点**（含第一范式 1NF 原子性要求）：
  1. ==每一列（属性）不可再分==（原子性，对应 **1NF**）；
  2. 同一个关系中不能出现相同的字段名；
  3. 关系中一般不能出现完全相同的两条记录（至少主键不同）；
  4. 任意交换两行的顺序不影响数据含义；
  5. 任意交换两列的顺序不影响数据含义。

### 2. 键（Key）、表间关系与三大完整性约束

- **候选键（Candidate Key）**：能唯一标识一条记录的最小字段或字段组合（一个表可有多个候选键，如 `学生表` 中的“学号”和“身份证号”；`成绩表(学号, 课程号, 成绩)` 中单个属性都不唯一，其候选键为复合键 `(学号, 课程号)`）。
- **主键（Primary Key，主码）**：从候选键中**指定的一个**作为主标识。
- **外键（Foreign Key）与主/从表**：某字段在当前表中不是主键（或只是复合主键的一部分），但在另一张表中充当主键，则称为外键。
  - **主表（父表）**：以外键作为主键的表（如 `student(学号 PK, 姓名, ...)`）。
  - **从表（子表）**：外键所在的表（如 `score(学号 FK, 课号, 成绩)`）。
- **关系数据库的三大完整性约束**：
  1. **实体完整性**：每个表必须有主键，且主键值必须==唯一且非空（`UNIQUE` & `NOT NULL`）==。
  2. **参照完整性**：从表中每条记录的外键值，必须在主表的主键中存在（或为空，若允许空值）；防止“主表删除某学生后，选课表留下孤儿学号”。
  3. **用户定义完整性**：依据业务逻辑设定的取值域限制（如 `CHECK(age >= 0 AND age <= 150)`、性别限定为 `{'男', '女'}`）。
- **范式化基础（Normalization 思路）**：关系数据库设计通过分解消除数据冗余及插入/删除/更新异常——**1NF** 要求列值原子不可再分；**2NF** 消除非主属性对复合主键的部分函数依赖；**3NF** 消除非主属性对主键的传递函数依赖。
- **主流 RDBMS 产品**：Oracle、MySQL、SQL Server、Access、PostgreSQL、SQLite。

### 3. 非关系型数据库（NoSQL）

- **定位与含义**：关系型数据库的核心优势是==事务强一致性==（如银行转账），但为维护一致性牺牲了超高并发读写性能；面对抖音、微信等海量高并发场景，非关系型数据库应运而生。**NoSQL 本意是 “Not Only SQL”（不仅是 SQL），而非 “No SQL”**，是对关系型数据库的补充而非彻底替代。
- **三大核心特点**：① 灵活的可扩展性（易于水平扩展）；② 灵活的数据模型（==无固定表结构==，不同记录可有不同字段，通常不执行连接操作）；③ 大数据高效读写。
- **四大 NoSQL 数据模型**：

| NoSQL 类型 | 核心结构与特点 | 典型代表 |
| :--- | :--- | :--- |
| **键值（Key-Value）数据库** | 类似哈希表，按 `Key` 极速读写 `Value` | Redis、Memcached |
| **列存储 / 列族（Column-oriented）** | 按列族组织海量稀疏数据，支持版本与时间戳（行键唯一检索） | HBase、Cassandra |
| **文档（Document）数据库** | 存储半结构化 JSON/BSON 文档，字段可动态增减 | MongoDB |
| **图形（Graph）数据库** | 以节点与边存储复杂网状关联（社交网络、知识图谱） | Neo4j |

---

## 三、SQL 语言全解

**SQL（Structured Query Language，结构化查询语言）**是关系数据库的标准语言（1987 年首次标准，SQL-92 使用最广泛，SQL-99 扩展）。

- **五大特点**：① **非过程性语言**（只需说明“做什么”，不需指定循环/分支等执行过程）；② 核心命令精简（常用仅 9 个）；③ 查询功能极强；④ 通用可移植；⑤ ==SQL 关键字不区分大小写==，语句可自由换行。
- **四大功能分类**：
  - **数据定义语言（DDL）**：`CREATE`、`ALTER`、`DROP`（操作表、索引结构）
  - **数据操纵语言（DML）**：`INSERT`、`UPDATE`、`DELETE`（增改删记录）
  - **数据查询语言（DQL）**：`SELECT`
  - **数据控制语言（DCL）**：`GRANT`（授权）、`REVOKE`（收回权限）
- **常用数据类型与运算符**：
  - 数据类型：`INT`（4 B 整数）、`DECIMAL`（定点数）、`FLOAT` / `DOUBLE`（实型）、`CHAR(N)`（定长字符串）、`VARCHAR(N)`（变长字符串）、`DATE`（日期）、`BLOB`（二进制大对象）。
  - 运算符：算术（`+ - * / %`）、比较（`> >= < <= = !=`）、字符模糊匹配（`LIKE` / `NOT LIKE`，`%` 匹配任意多字符、`_` 匹配单个字符）、范围（`BETWEEN ... AND ...`）、逻辑（`NOT`、`AND`、`OR`）、集合成员（`IN` / `NOT IN`）、集合运算（`UNION` 并、`INTERSECT` 交、`EXCEPT` 差）。

### 1. DDL 与 DML：建表、删表与增删改

```sql
-- 1. 建表（含主键、非空、CHECK 约束、外键约束）
CREATE TABLE 读者登记 (
    借书证号 CHAR(8)  PRIMARY KEY,
    姓名     CHAR(20) NOT NULL,
    性别     CHAR(2)  CHECK(性别 IN ('男', '女')),
    年龄     INT      CHECK(年龄 >= 0 AND 年龄 <= 150),
    专业     CHAR(10)
);

-- 外键示例（SQLite 需先执行 PRAGMA FOREIGN_KEYS=ON;）
CREATE TABLE stu2 (
    number INT,
    FOREIGN KEY (number) REFERENCES stu1(number)
);

-- 2. 修改表结构（ALTER）与删除整张表（DROP）
ALTER TABLE 读者登记 ADD COLUMN 电话 VARCHAR(20);
DROP TABLE IF EXISTS 读者登记;

-- 3. 插入记录（INSERT INTO）——字段数与值一一对应，全字段插入可省略字段列表
INSERT INTO 读者登记 (借书证号, 姓名, 性别, 年龄, 专业)
VALUES ('20090101', '王一平', '男', 19, '计算机');

-- 4. 修改记录（UPDATE ... SET ... WHERE ...）
-- 警告：省略 WHERE 子句会修改表中所有记录！
UPDATE 读者登记 SET 年龄 = 18 WHERE 借书证号 = '20090101';

-- 5. 删除记录（DELETE FROM ... WHERE ...）
-- 警告：省略 WHERE 子句会清空表中所有记录（表结构仍在）！
DELETE FROM 读者登记 WHERE 年龄 < 20;
```

### 2. DQL：`SELECT` 查询、排序、分组聚合与多表连接

**标准查询骨架**：
```sql
SELECT [ALL | DISTINCT] <目标列或表达式> [AS 别名], ...
FROM <表1> [, <表2> ...]
[WHERE <行过滤条件或连接条件>]
[GROUP BY <分组列> [HAVING <分组过滤条件>]]
[ORDER BY <排序列> [ASC | DESC], ...];
```

```sql
-- ① 投影与去重（DISTINCT）
SELECT 借书证号, 姓名, 年龄 FROM 读者登记;
SELECT DISTINCT 专业 FROM 读者登记;

-- ② 条件过滤与排序（ORDER BY 默认 ASC 升序，DESC 降序）
SELECT * FROM 读者登记
WHERE 年龄 = 20 AND 性别 = '女';

SELECT * FROM 读者登记
ORDER BY 年龄 DESC;

-- ③ 聚合统计（COUNT(*) / COUNT(列) / SUM / AVG / MIN / MAX）与分组（GROUP BY + HAVING）
SELECT COUNT(*) AS 总人数, MIN(年龄) AS 最小年龄, AVG(年龄) AS 平均年龄
FROM 读者登记;

-- 统计各专业人数，并筛出计算机专业（WHERE 先于分组过滤行，HAVING 后于分组过滤组）
SELECT 专业, COUNT(*) AS 人数
FROM 读者登记
GROUP BY 专业
HAVING 专业 = '计算机';

-- ④ 多表等值连接查询（也可用标准 INNER JOIN ... ON ...）
SELECT 读者登记.借书证号, 姓名, 专业
FROM 读者登记, 借阅表
WHERE 读者登记.借书证号 = 借阅表.借书证号;

-- 等价的显式 JOIN 写法
SELECT r.借书证号, r.姓名, r.专业
FROM 读者登记 AS r
INNER JOIN 借阅表 AS b ON r.借书证号 = b.借书证号;
```

> [!warning] `WHERE` 与 `HAVING` 的核心区别
> - **`WHERE`**：作用于基表每一条**原始记录**，在 `GROUP BY` 分组之前筛选，**不能直接包含聚合函数**（如不能写 `WHERE COUNT(*) > 5`）。
> - **`HAVING`**：作用于 `GROUP BY` 形成的**分组结果**，可以使用 `COUNT(*)`、`AVG()` 等聚合函数进行组级筛选。

---

## 四、SQLite 数据库与 Python `sqlite3` 编程

### 1. SQLite 简介与命令行点命令

- **SQLite**（由 D. Richard Hipp 于 2000 年 5 月发布，现为 SQLite 3）：开源嵌入式轻型关系型数据库，单文件存储、零服务器配置、内存占用仅数百 KB，原生内置于 Python 标准库（`import sqlite3` 无需额外安装）。
- **核心区分**：==SQL 语句不区分大小写（需以 `;` 结尾），而 SQLite 控制台点命令（`.` 开头）区分大小写且不加 `;`==！

| SQLite 点命令 | 功能说明 |
| :--- | :--- |
| `.open FILE` / `.save FILE` | 打开（不存在则创建）或保存持久化数据库文件（默认启动连入内存临时库） |
| `.databases` / `.tables` | 显示当前已附加数据库 / 显示当前库中全部数据表 |
| `.schema [TABLE]` / `.fullschema` | 查看建表 DDL 语句与完整模式定义 |
| `.header on/off` / `.mode MODE` | 开启表头 / 设置输出格式（`list`、`column`、`table`、`box`、`markdown`） |
| `.separator "\t"` / `.import FILE TABLE` | 设置分隔符并从 UTF-8 文本文件导入数据表 |
| `.read FILENAME` / `.dump [OBJ]` | 执行外部 `.sql` 脚本文件 / 将数据库导出为 SQL 脚本 |
| `.output FILE` / `.excel` | 重定向查询输出到文件或直接导出在 Excel 打开 |
| `.quit` / `.exit` | 退出 `sqlite3` 命令行 |

> [!tip] SQLite 外键与文件 I/O 特性
> - **外键强制检查**：SQLite 默认关闭外键检查，启用参照完整性约束必须先执行 `PRAGMA FOREIGN_KEYS=ON;`。违规插入会报错 `FOREIGN KEY constraint failed`，违反 `CHECK` 约束会报错 `CHECK constraint failed`。
> - **读写二进制文件（BLOB）**：命令行内置 `readfile('a.jpg')` 与 `writefile('b.jpg', img)`，可将图像/文本直接存入 `BLOB` 字段或导回磁盘。

### 2. Python `sqlite3` 七步标准操作与完整范例

```mermaid
flowchart LR
    S1["1. import sqlite3"] --> S2["2. conn = sqlite3.connect('db')"]
    S2 --> S3["3. cur = conn.cursor()"]
    S3 --> S4["4. cur.execute(sql, params)"]
    S4 --> S5["5. conn.commit() (写操作必调)"]
    S5 --> S6["6. cur.fetchall() / fetchone()"]
    S6 --> S7["7. cur.close() & conn.close()"]
```

| 游标（Cursor）方法 | 返回值与行为 |
| :--- | :--- |
| `cur.execute(sql[, params])` | 执行单条 SQL 语句；支持 `?` 占位符传元组防注入 |
| `cur.executemany(sql, seq)` | 批量执行同一条参数化 SQL（插入多条记录极高效） |
| `cur.fetchone()` | 提取下一条记录（返回元组），耗尽时返回 `None` |
| `cur.fetchmany(size)` | 提取最多 `size` 条记录（返回元组列表），耗尽时返回 `[]` |
| `cur.fetchall()` | 一次性提取全部剩余记录（返回元组列表） |
| `cur.close()` | 关闭游标释放资源 |

> [!example]- 完整范例：创建 `teaching.db`、`course` 表、参数化插入与多种方式查询（第 19 讲原题）
> ```python
> import sqlite3
>
> # 1-2. 连接数据库（文件不存在则自动创建）并创建游标
> conn = sqlite3.connect("teaching.db")
> cur = conn.cursor()
>
> # 3. 创建数据表（含主键与 CHECK 约束）
> cur.execute("""
>     CREATE TABLE IF NOT EXISTS course (
>         id   CHAR(6) PRIMARY KEY,
>         name VARCHAR(20),
>         hour INTEGER CHECK(hour >= 0)
>     )
> """)
>
> # 4. 插入记录：直接写 SQL、? 占位符参数化、executemany 批量插入
> cur.execute("INSERT OR IGNORE INTO course(id, name, hour) VALUES('KC0001', '大学计算机基础', 56)")
>
> cnumb, cname, chour = "KC0002", "C++程序设计", 64
> cur.execute("INSERT OR IGNORE INTO course(id, name, hour) VALUES(?, ?, ?)", (cnumb, cname, chour))
>
> # 批量插入示例
> # cur.executemany("INSERT INTO tmp VALUES(?, ?)", [(1, 2), (3, 4), (5, 6)])
>
> # 5. 提交事务（增删改之后必须调用，否则关闭后修改丢失！）
> conn.commit()
>
> # 6. 查询与遍历结果
> cur.execute("SELECT * FROM course")
> rows = cur.fetchall()          # [('KC0001', '大学计算机基础', 56), ('KC0002', 'C++程序设计', 64)]
> for row in rows:
>     print(row)
>
> # 也可使用 fetchone() / fetchmany(n) 逐批读取（例如每 5 条暂停分页）
> cur.execute("SELECT * FROM course")
> while True:
>     batch = cur.fetchmany(2)
>     if not batch:              # 或 fetchone() 时判断 if res is None:
>         break
>     print(batch)
>
> # 7. 关闭游标与数据库连接
> cur.close()
> conn.close()
> ```
