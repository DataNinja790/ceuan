#!/bin/bash
echo "===== 启动混合压测：SET、GET、DEL 并发执行 ====="
# SET 输出写入 set.log
redis-benchmark -p 7000 -c 12 -n 100000 -t set -r 100000 > set.log 2>&1 &
PID1=$!
echo "SET 压测进程 PID: $PID1"

# GET 输出写入 get.log
redis-benchmark -p 7000 -c 12 -n 100000 -t get -r 100000 > get.log 2>&1 &
PID2=$!
echo "GET 压测进程 PID: $PID2"

# DEL 输出写入 del.log
redis-benchmark -p 7000 -c 12 -n 100000 -t del -r 100000 > del.log 2>&1 &
PID3=$!
echo "DEL 压测进程 PID: $PID3"

wait $PID1 $PID2 $PID3
echo "===== 全部压测任务执行完成 ====="
echo "查看日志命令：cat get.log / cat del.log / cat set.log"
