# 1. 声明最低 CMake 版本和项目名称
cmake_minimum_required(VERSION 3.10)
project(ceuan C)

# 2. 设置 C 语言标准 (对应 -std=c99)
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

# 默认使用 Release 模式（对应 -O2），如果 CLion 里选了 Debug 就会自动变 -g
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Release" CACHE STRING "Build type" FORCE)
endif()

# 3. 设置宏定义和头文件路径 (对应 -D_POSIX_C_SOURCE=200112L 和 -I include)
add_definitions(-D_POSIX_C_SOURCE=200112L)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

# 4. 设置严格的编译警告参数 (对应 CFLAGS)
add_compile_options(
        -Wall -Wextra -Wpedantic -Wshadow -Wwrite-strings
        -Wunused-variable -Wunused-parameter -Wunused-function -Wunused-value
        -Wconversion -Wsign-conversion -Wuninitialized -Wnull-dereference
)

# ================= 核心优化：统一定义输出目录 =================
# 强制将所有可执行文件输出到你根目录下的 build/bin 中
set(OUTPUT_BIN_DIR "${CMAKE_CURRENT_SOURCE_DIR}/build/bin")
# ==============================================================

# 5. 收集业务代码 (src目录下的所有 .c 文件)
file(GLOB SRC_ALL_FILES "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c")

# 剔除 main.c，剩下的作为业务模块
list(REMOVE_ITEM SRC_ALL_FILES "${CMAKE_CURRENT_SOURCE_DIR}/src/main.c")

# 把业务模块编译成一个静态库 (对应 Makefile 里的 MODULE_ALL_OBJ)
add_library(ceuan_modules STATIC ${SRC_ALL_FILES})

# 6. 编译主程序 (对应 SRC_MAIN_BIN)
add_executable(ceuan-server src/main.c)
# 链接业务模块库
target_link_libraries(ceuan-server PRIVATE ceuan_modules)
# 指定主程序输出到 build/bin
set_target_properties(ceuan-server PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${OUTPUT_BIN_DIR}")

# 7. 编译测试代码 (对应 TESTS_ALL_BIN)
# 获取 tests 目录下所有的 .c 文件
file(GLOB TESTS_ALL_FILES "${CMAKE_CURRENT_SOURCE_DIR}/tests/*.c")

# 遍历每个测试文件，分别生成可执行文件
foreach(TEST_FILE ${TESTS_ALL_FILES})
    # 提取文件名（去掉 .c 后缀）
    get_filename_component(TEST_NAME ${TEST_FILE} NAME_WE)

    # 生成测试可执行文件
    add_executable(${TEST_NAME} ${TEST_FILE})
    # 测试文件也需要链接业务模块库
    target_link_libraries(${TEST_NAME} PRIVATE ceuan_modules)
    # 指定测试程序也输出到 build/bin
    set_target_properties(${TEST_NAME} PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${OUTPUT_BIN_DIR}")
endforeach()

# 8. 添加自定义的 run 目标
# 注意：因为程序放在了 build/bin，所以运行的时候要确保工作目录正确
add_custom_target(run
        COMMAND ./bin/ceuan-server
        DEPENDS ceuan-server
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/build"
        COMMENT "Running ceuan-server from build directory..."
)