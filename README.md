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
## ✅ 代码开发规范  
1. 头文件规范：所有对外全局函数必须在对应 .h 声明，.c 文件必须引入自身头文件，校验声明与实现一致性
2. 作用域规范：仅内部使用的回调、工具函数统一加 static 修饰，隔离文件作用域，杜绝全局污染
3. 原型规范：无参函数强制写 func(void)，禁止空括号老式 C89 写法
4. 类型规范：严格区分 size_t/ssize_t，IO 返回值统一使用有符号 ssize_t，规避无符号溢出 bug
5. 变量规范：中间语义变量统一命名（tmp_/cur_/ret_），拒绝单字母、无意义临时变量
6. 编译规范：全程零警告编译，禁止全局关闭严格告警，特殊场景局部屏蔽告警

## 🎯 项目优势 & 学习价值
- 完整复刻小型数据库核心架构，理解 KV 存储、哈希表、命令调度底层原理
- 极致规范的 C 语言工程实践，适配企业级代码标准
- 从零实现内存安全机制，彻底吃透 ASAN 内存检测、编译告警原理
- 模块化解耦设计，适合二次开发、功能扩展

## 📄 开源协议
本项目采用 **MIT 开源协议**，详见 [LICENSE](./LICENSE) 文件。