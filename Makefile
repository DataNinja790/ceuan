.PHONY: clean mkdirs ceuan-server tests build run

# 构建的目录
BUILD_DIR := build
# 存放可执行文件的目录
BIN_DIR := $(BUILD_DIR)/bin
# 存放.o文件的目录
OBJ_DIR := $(BUILD_DIR)/obj
# 存放业务代码的目录
SRC_DIR := src
# 存放测试代码的目录
TESTS_DIR := tests
# 业务代码的main函数所在的文件名
SRC_MAIN_NAME := main

# 获取业务目录下所有的.c文件路径
SRC_ALL := $(wildcard $(SRC_DIR)/*.c)
# 获取业务目录下除了主main外的.c文件路径
MODULE_ALL := $(filter-out $(SRC_DIR)/$(SRC_MAIN_NAME).c, $(SRC_ALL))
# 获取测试目录下所有的.c文件路径
TESTS_ALL := $(wildcard $(TESTS_DIR)/*.c)

# 替换出业务目录下所有的.c文件编译成.o的文件路径
SRC_ALL_OBJ := $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRC_ALL))
# 替换出业务目录下除了主main外的.c文件编译成.o的文件路径
MODULE_ALL_OBJ := $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(MODULE_ALL))
# 替换出测试目录下所有的.c文件编译成.o的文件路径
TESTS_ALL_OBJ := $(patsubst $(TESTS_DIR)/%.c, $(OBJ_DIR)/%.o, $(TESTS_ALL))

# 主业务编译出来的可执行文件的路径
SRC_MAIN_BIN := $(BIN_DIR)/ceuan-server
# 测试代码编译出来的可执行文件的路径
TESTS_ALL_BIN := $(patsubst $(TESTS_DIR)/%.c, $(BIN_DIR)/%, $(TESTS_ALL))

# 编译参数
CFLAGS := -g -O2 -std=c99 -D_POSIX_C_SOURCE=200112L -I include \
-Wall -Wextra -Wpedantic -Wshadow -Wwrite-strings \
-Wunused-variable -Wunused-parameter -Wunused-function -Wunused-value \
-Wconversion -Wsign-conversion -Wuninitialized -Wnull-dereference \
-Wformat -Wformat-security -Warray-bounds -Wundef \
-Wmissing-prototypes -Wstrict-prototypes -Werror

# ASAN版本替换O2为O0，保留全部警告
CFLAGS_ASAN := -g -O0 -std=c99 -D_POSIX_C_SOURCE=200112L -I include -fsanitize=address \
-Wall -Wextra -Wpedantic -Wshadow -Wwrite-strings \
-Wunused-variable -Wunused-parameter -Wunused-function -Wunused-value \
-Wconversion -Wsign-conversion -Wuninitialized -Wnull-dereference \
-Wformat -Wformat-security -Warray-bounds -Wundef \
-Wmissing-prototypes -Wstrict-prototypes -Werror

# 链接参数
LDFLAGS =
LDFLAGS_ASAN := -fsanitize=address
LDLIBS =

# 检测是否开启了内存泄漏检测，如果开启了则使用有内存泄漏参数的编译参数
ASAN ?= 0
ifeq ($(ASAN), 1)
    CFLAGS := $(CFLAGS_ASAN)
	LDFLAGS := $(LDFLAGS_ASAN)
endif

# 编译项目和全部测试代码
all: build tests
	@echo "全部编译完成"

# 把业务目录所有.c编译成.o的命令
$(SRC_ALL_OBJ): $(OBJ_DIR)/%.o : $(SRC_DIR)/%.c mkdirs
	gcc $(CFLAGS) -c $< -o $@

# 把测试目录下的所有.c编译成.o的命令
$(TESTS_ALL_OBJ): $(OBJ_DIR)/%.o : $(TESTS_DIR)/%.c mkdirs
	gcc $(CFLAGS) -c $< -o $@

# 编译出单个测试的可执行文件的命令
$(TESTS_ALL_BIN): $(BIN_DIR)/% : $(OBJ_DIR)/%.o $(MODULE_ALL_OBJ)
	gcc $(LDFLAGS) $(LDIBS) $^ -o $@

# 编译项目的可执行文件的命令
build: $(SRC_ALL_OBJ)
	gcc $(LDFLAGS) $(LDIBS) $^ -o $(SRC_MAIN_BIN)
	@echo "项目编译完成"

# 编译项目的可执行文件并运行程序
run: build
	./$(SRC_MAIN_BIN)

# 编译所有测试代码的可执行文件的命令
tests: $(TESTS_ALL_BIN)
	@echo "测试代码全部编译完成"

# 创建构建时需要的目录
mkdirs:
	mkdir -p $(BUILD_DIR) $(BIN_DIR) $(OBJ_DIR)

# 清理构建目录的命令
clean:
	rm -rf $(BUILD_DIR) $(BIN_DIR) $(OBJ_DIR)