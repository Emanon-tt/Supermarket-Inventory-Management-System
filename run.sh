#!/usr/bin/env bash

set -e

echo "编译 C 程序 supermarket..."
gcc -o supermarket main.c

echo "启动 FastAPI 服务..."
uvicorn app:app --host 0.0.0.0 --port 8000

