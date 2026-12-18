# Ceuan

![Language](https://img.shields.io/badge/language-C99-blue)
![Protocol](https://img.shields.io/badge/protocol-RESP-red)
![Platform](https://img.shields.io/badge/platform-Linux%20%7C%20WSL-lightgrey)
![Build](https://img.shields.io/badge/build-CMake-informational)
![License](https://img.shields.io/badge/license-MIT-green)

> 用 C99 实现的轻量级内存 KV 数据库，实现 Redis RESP 协议常用子集，基于 Linux epoll 的单线程事件循环。

## 简介

Ceuan 是一个小型内存键值数据库，服务端使用单线程 Reactor 模型处理网络连接，使用自行实现的哈希字典存储数据，并实现了 Redis RESP 协议的常用子集，可以直接通过 `redis-cli` 访问。

当前版本聚焦于 **string 类型** 的读写，支持 `GET`、`SET`、`DEL`、`KEYS` 等常用命令，以及通过 `EX` / `PX` 设置键过期时间。项目规模小、模块划分清晰、无第三方依赖，适合作为学习 Redis 核心机制（事件循环、RESP 协议、哈希表扩容、内存管理）的 C 语言工程示例，也可作为轻量原型服务的底座。

> 项目尚未进行生产级加固，不建议直接用于生产环境。

## 特性

- **纯 C 实现**：以 C99 为基础，仅依赖标准库和 Linux/POSIX 系统接口，无第三方依赖。
- **Redis 协议**：实现 RESP 数组解析与常用响应类型，可使用 `redis-cli` 连接；提供 `CONFIG` / `INFO` 兼容响应以适配部分 `redis-benchmark` 场景。
- **epoll 网络层**：非阻塞 socket、每连接独立的读/写缓冲区，支持半包缓存与多报文连续处理，按事件驱动回写数据。
- **动态哈希字典**：链式哈希表，支持自动扩容、渐进式 rehash，以及自定义的哈希、比较和释放回调。
- **键过期**：`SET` 支持 `EX` / `PX` 选项，访问过期键时惰性删除；过期时间使用单调时钟计算。
- **统一命令分发**：命令通过字典注册，新增命令只需实现处理函数并注册即可。
- **模块化分层**：网络层、命令层、存储层和基础容器彼此解耦，头文件与实现一一对应。
- **严格编译告警**：CMake 中开启了 `-Wall`、`-Wextra`、`-Wpedantic`、`-Wconversion`、`-Wshadow` 等严格告警选项。

## 系统架构

```text
redis-cli / RESP client
          │  RESP
          ▼
┌──────────────────────────────────┐
│ ceuan_network（epoll）           │
│  per-connection recv/send buffer │
└────────────────┬─────────────────┘
                 │ 一个完整 RESP 报文
                 ▼
┌──────────────────────────────────┐
│ cmd_parse → ceuan_cmd            │
│  解析为 args[] → 按命令名分发    │
└────────────────┬─────────────────┘
                 │
                 ▼
┌──────────────────────────────────┐
│ ceuan_db                         │
│  data_dict + expire_dict         │
└────────────────┬─────────────────┘
                 │
                 ▼
┌──────────────────────────────────┐
│ dict / dict_table                │
│  链地址法哈希表 + 渐进式 rehash  │
└──────────────────────────────────┘
```

一次请求的处理流程：

1. `ceuan_network_wait_packet` 通过 epoll 等待连接事件，把产生的完整 RESP 报文及其对应的 fd 返回给主循环。
2. `cmd_parse_parse` 把报文解析成 `dynamic_buffer` 参数数组。
3. `ceuan_cmd_dispatch` 取 `args[0]` 作为命令名（大小写不敏感），查找并执行对应的命令处理函数。
4. 命令处理函数读写 `ceuan_db`，并将 RESP 响应写入 `send_buf`。
5. 响应被追加到对应连接的写缓冲区，由网络层在 `EPOLLOUT` 事件中发送；未发送完的数据保留在缓冲区中等待下次事件。

主要设计点：

- **增量 rehash**：字典扩容时保留新旧两张表，每次字典操作迁移一个桶，避免一次性 rehash 造成的停顿；迁移期间查找会依次访问两张表。
- **过期机制**：`data_dict` 保存键值数据，`expire_dict` 保存键到过期时间戳的映射；读取、判断存在、设置及枚举键时触发过期检查。
- **内存所有权**：命令层创建的 key（`fixed_buffer`）和 value（`value_obj`）在写入成功后由数据库接管；写入失败则由调用方释放。
- **命令与值类型**：命令表是 `dict`；值通过 `value_obj` 包装，当前主要使用 `OBJ_DYNAMIC_BUFFER` 表示字符串，`OBJ_LIST` 为后续扩展预留。

## 快速开始

### 环境要求

| 依赖 | 说明 |
| --- | --- |
| Linux | 代码使用了 `epoll`、`unistd.h`、`MSG_NOSIGNAL` 等 Linux/POSIX 接口；Windows 环境请使用 WSL |
| GCC / Clang | 编译选项为 GCC 风格告警参数 |
| CMake | 仅使用 `CMakeLists.txt` 时最低 3.10；使用 `CMakePresets.json`（Presets 版本 6）需要 CMake 3.25 及以上 |
| GNU Make | `CMakePresets.json` 使用 `Unix Makefiles` 生成器 |

### 构建

使用 CMake 预设：

```bash
# Debug 构建
cmake --preset debug
cmake --build --preset debug

# Release 构建
cmake --preset release
cmake --build --preset release
```

也可以直接使用 CMake 命令：

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

构建产物统一输出到 `build/bin/`：

- `build/bin/ceuan-server`：服务端可执行文件
- `build/bin/test_*`：每个测试文件对应的可执行文件

### 启动

```bash
# 默认监听 0.0.0.0:23826
./build/bin/ceuan-server

# 指定监听地址与端口
./build/bin/ceuan-server -h 127.0.0.1 -p 6379
```

| 参数 | 说明 | 默认值 |
| --- | --- | --- |
| `-h` | 监听 IP | `0.0.0.0` |
| `-p` | 监听端口 | `23826` |

按 `Ctrl+C` 可退出服务并释放资源。当前版本没有配置文件。

### 快速体验

使用 `redis-cli`：

```bash
redis-cli -p 23826 SET user:1 alice
redis-cli -p 23826 GET user:1
redis-cli -p 23826 SET session:1 token NX PX 60000
redis-cli -p 23826 KEYS 'user:*'
redis-cli -p 23826 DEL user:1
redis-cli -p 23826 PING
```

也可以直接发送原生 RESP 报文：

```bash
printf '*3\r\n$3\r\nSET\r\n$3\r\nkey\r\n$5\r\nvalue\r\n' | nc 127.0.0.1 23826
# 返回：+OK
```

## 命令参考

| 命令 | 语法 | 说明 |
| --- | --- | --- |
| `PING` | `PING` | 返回 `+hello`（注意不是 Redis 的 `PONG`） |
| `SET` | `SET key value [NX \| XX] [EX seconds \| PX milliseconds]` | 写入字符串；成功返回 `+OK`，`NX` / `XX` 条件不满足时返回空批量（nil） |
| `GET` | `GET key` | 获取字符串值；键不存在或值类型不匹配时返回空批量（nil） |
| `DEL` | `DEL key [key ...]` | 删除一个或多个键，返回实际删除的键数量 |
| `KEYS` | `KEYS pattern` | 返回匹配 pattern 的键数组，支持 `*` 和 `?` 通配符 |
| `CONFIG` | `CONFIG GET <param>` | 兼容占位命令，固定返回 `hz`、`maxmemory` 等配置数组 |
| `INFO` | `INFO` | 兼容占位命令，固定返回服务器信息文本 |

`SET` 支持的选项：

| 选项 | 说明 |
| --- | --- |
| `NX` | 仅当 key 不存在时写入 |
| `XX` | 仅当 key 存在时写入 |
| `EX seconds` | 设置过期时间，单位为秒 |
| `PX milliseconds` | 设置过期时间，单位为毫秒 |

行为说明：

- 命令名大小写不敏感；`KEYS` 的 pattern 支持 `*`（任意长度）和 `?`（任意单个字节）。
- key 和 value 按长度存储和比较，支持二进制数据；空 key 会被拒绝，空 value 可以正常设置。
- 过期检测在访问键时惰性执行（`GET` / `SET` 等操作以及 `KEYS` 枚举时），当前没有独立的 `EXPIRE` / `TTL` 命令，也没有后台主动过期清理。
- 错误响应采用 RESP error 类型，当前错误文案为中文。
- `CONFIG` 与 `INFO` 为兼容 `redis-benchmark` 的固定响应，返回内容不代表运行时真实配置（例如 `INFO` 中的端口是固定值）。

## 项目结构

```text
ceuan/
├── CMakeLists.txt          # 构建脚本：静态库、服务端与测试可执行文件
├── CMakePresets.json       # Debug / Release / RelWithDebInfo 预设
├── LICENSE                 # MIT 许可证
├── README.md
├── include/                # 所有对外接口声明
│   ├── ceuan_cmd.h         # 命令分发接口
│   ├── ceuan_db.h          # KV 存储接口
│   ├── ceuan_network.h     # epoll 网络层接口
│   ├── cmd_generic.h       # 通用命令（DEL / KEYS / CONFIG / INFO / PING）
│   ├── cmd_parse.h         # RESP 报文解析与参数缓存池
│   ├── cmd_string.h        # string 命令（GET / SET）
│   ├── conn.h              # 连接结构体与读写缓冲区
│   ├── dict.h              # 增量 rehash 哈希字典
│   ├── dict_entry.h        # 字典条目
│   ├── dict_table.h        # 单张哈希表
│   ├── dict_value.h        # 字典值类型（指针 / uint64）
│   ├── dynamic_array.h     # 动态数组
│   ├── dynamic_buffer.h    # 可扩容缓冲区
│   ├── fixed_buffer.h      # 固定长度缓冲区
│   ├── list.h              # 双向链表
│   ├── res_utils.h         # RESP 响应生成与完整报文长度判断
│   ├── utils.h             # 时间、数字解析、glob 匹配等工具
│   └── value_obj.h         # 带类型的值对象
├── src/                    # 实现文件，与 include 基本一一对应
│   ├── main.c              # 程序入口、参数解析、主循环
│   └── ...
└── tests/                  # 各模块的手工验证程序
```

## 测试

`tests/` 下的每个 `.c` 文件会被 CMake 编译为 `build/bin/` 下的同名可执行文件，例如：

```bash
cmake --build --preset debug

./build/bin/test_dynamic_buffer
./build/bin/test_dict
./build/bin/test_ceuan_db
./build/bin/test_ceuan_cmd
```

当前测试以独立演示程序为主，通过打印结果供人工核对，尚未接入 CTest，也没有统一的断言框架。其中 `test_ceuan_network` 是一个常驻的回显服务，用于网络层联调，会一直监听 6394 端口直到手动结束。

端到端功能建议配合 `redis-cli` 进行验证。

## 已知限制

- **平台**：依赖 epoll 等 Linux 接口，当前仅支持 Linux（Windows 用户可使用 WSL）。
- **模型**：单进程单线程事件循环，不支持多核扩展；命令执行期间会阻塞事件循环。
- **数据能力**：目前只实现了 string 类型相关命令，暂不支持 list、hash、set、zset 等数据结构。
- **过期**：仅支持通过 `SET` 的 `EX` / `PX` 设置过期时间，没有 `EXPIRE` / `TTL`，且过期清理是惰性的。
- **持久化与高可用**：没有 RDB/AOF 持久化、主从复制、哨兵或集群能力。
- **安全**：没有认证、ACL、TLS 和连接/内存上限控制。
- **兼容性**：`CONFIG` / `INFO` 为占位实现，部分 Redis 命令与行为尚未实现。
- **测试**：测试程序未接入 CTest，缺少自动化断言与覆盖率统计。

## Roadmap

- [ ] 接入 CTest，补充断言式单元测试，并增加 ASAN 构建选项
- [ ] 实现 `EXPIRE` / `TTL` / `PTTL` 等过期相关命令及主动过期清理
- [ ] 扩展更多数据类型与常用命令
- [ ] 支持真实配置（端口、最大内存、过期策略等），替换 `CONFIG` / `INFO` 占位响应
- [ ] 增加连接数量、缓冲区大小等资源限制
- [ ] 评估持久化与多线程/多 Reactor 扩展方案

## 贡献

欢迎通过 Issue 和 Pull Request 参与项目改进。提交代码时请尽量遵循以下约定：

- 保持 C99 + POSIX 实现，不引入第三方依赖。
- 使用现有 CMake 配置构建，尽量不引入新的编译警告。
- 新增命令时实现对应处理函数，并在 `ceuan_cmd_init` 中注册。
- 新增或修改模块时，同步更新头文件声明与测试程序。

## License

本项目基于 [MIT License](LICENSE) 开源。

Copyright (c) 2026 fy and contributors
