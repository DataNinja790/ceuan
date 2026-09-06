# Ceuan - 轻量内存 KV 数据库
## 📖 项目简介  
Ceuan 是一款基于标准 C99 开发的轻量、高性能内存键值（KV）数据库，主打极简架构、零第三方依赖、高代码规范、可嵌入式部署。
项目参考 Redis 核心设计思想，实现基础 KV 存储、命令解析、动态缓冲区、哈希字典、网络服务能力，全程遵循严格 GCC 编译告警规范，零编译警告、零内存泄漏，适合作为后端基础组件、C 语言工程练手、轻量化服务底座。
  
## ✨ 核心特性
- 纯原生 C99 实现：无任何第三方库依赖，跨平台、轻量高效
- 严格工程规范：全量开启 GCC 严格告警（Wall/extra/pedantic），Werror 强制规范，零编译告警
- 高性能哈希字典：自定义 dict 哈希结构，支持自定义键值比对、哈希、释放回调，灵活解耦
- 动态缓冲区封装：自适应扩容动态缓冲区，规避静态数组越界、内存浪费问题
- 模块化架构：网络层、命令层、存储层、工具层完全解耦，职责清晰
- 安全内存管理：支持 ASAN 内存检测，全程规避内存泄漏、野指针、越界访问
- 标准命令分发机制：统一命令注册、解析、调度流程，易于扩展新指令
- 规范代码约束：内部回调 static 隔离、对外接口统一头文件声明，杜绝全局符号污染
  
## 🛠️ 技术栈 & 编译规范
- 编程语言：C99（严格遵循 ISO 标准，禁用 GCC 扩展）
- 编译工具：GCC
- 构建工具：原生 Makefile（无 CMake 依赖）
- 检测工具：AddressSanitizer（ASAN）内存泄漏检测
- 常规编译：O2 性能优化，开启全量严格告警、类型校验、作用域检测
- ASAN 编译：O0 关闭优化，注入内存检测桩代码，链接 ASAN 运行库
- 强制规范：缺失原型、变量遮蔽、类型转换、指针非法操作全部拦截报错
  
## 📁 项目目录结构  
ceuan/  
├── include/                # 头文件目录，所有对外接口声明  
│   ├── ceuan_cmd.h         # 命令模块对外总接口  
│   ├── ceuan_db.h          # KV 数据库核心存储接口  
│   ├── ceuan_network.h     # epoll 网络服务主模块  
│   ├── cmd_generic.h       # 通用配置类命令  
│   ├── cmd_parse.h         # RESP 协议解析  
│   ├── cmd_string.h        # string 字符串类型命令  
│   ├── conn.h              # 客户端连接管理  
│   ├── dict.h              # 哈希字典对外接口  
│   ├── dict_entry.h        # dict 条目结构体  
│   ├── dict_table.h        # dict 哈希表实现  
│   ├── dynamic_array.h     # 动态数组容器  
│   ├── dynamic_buffer.h    # 动态扩容缓冲区  
│   ├── fixed_buffer.h      # 固定大小缓冲区  
│   ├── list.h              # 双向链表工具  
│   ├── res_utils.h         # RESP 响应生成工具  
│   ├── utils.h             # 通用工具函数（时间、工具辅助）  
│   └── value_obj.h         # KV 值对象封装  
├── src/                    # C 源码实现目录，与 include 头文件一一对应  
│   ├── ceuan_cmd.c  
│   ├── ceuan_db.c  
│   ├── ceuan_network.c  
│   ├── cmd_generic.c  
│   ├── cmd_parse.c  
│   ├── cmd_string.c  
│   ├── conn.c  
│   ├── dict.c  
│   ├── dict_entry.c  
│   ├── dict_table.c  
│   ├── dynamic_array.c  
│   ├── dynamic_buffer.c  
│   ├── fixed_buffer.c  
│   ├── list.c  
│   ├── res_utils.c  
│   ├── utils.c  
│   ├── value_obj.c  
│   └── main.c              # 程序入口、信号处理  
├── Makefile                # 工程构建脚本  
├── LICENSE                 # MIT 开源协议  
└── README.md               # 项目说明文档
  
## 🚀 编译 & 运行（一定要在ceuan这个目录下操作）
### 1. 常规编译并运行（生产模式）
```
make clean
```
```
make run
```
### 2. 常规编译（生产模式）  
```
make clean
```
```
make build
```
### 3. ASAN 编译（内存调试模式）  
用于检测内存泄漏、缓冲区越界、野指针等问题 
```
make clean
```
```
make ASAN=1 build
```
### 4. 运行程序  
```
./build/bin/ceuan-server
```
### 5. 清理编译产物  
```
make clean
```
## 📜 支持指令与参数

| 命令 | 调用格式 | 参数说明 | 返回值 |
|---|---|---|---|
| SET | `SET key value [NX\|XX] [EX seconds] [PX milliseconds]` | NX：不存在才设置；XX：存在才设置；EX：秒过期；PX：毫秒过期 | OK / (nil) |
| GET | `GET key` | key：查询的键名 | value / (nil) |
| DEL | `DEL key [key ...]` | 支持传入多个key空格分隔 | 删除成功数量 |
| KEYS | `KEYS pattern` | 支持通配符 `*`(任意多个字符)、`?`(单个字符) | 匹配到的key列表 |

### 使用示例
```redis
set name ceuan NX EX 30
get name
del k1 k2
keys user?
keys test*
```

## 📄 开源协议
本项目采用 **MIT 开源协议**，详见 [LICENSE](./LICENSE) 文件。