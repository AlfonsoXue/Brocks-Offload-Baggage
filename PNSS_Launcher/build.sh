#!/usr/bin/env bash
# 在 Linux 以 MinGW-w64 交叉編譯 Windows x64 執行檔。
# 需要套件：gcc-mingw-w64-x86-64 binutils-mingw-w64-x86-64
set -euo pipefail
cd "$(dirname "$0")"
x86_64-w64-mingw32-windres -c 65001 resource.rc -O coff -o resource.o
x86_64-w64-mingw32-gcc -municode -mwindows -O2 -s -Wall -Wextra \
    -finput-charset=UTF-8 -fexec-charset=UTF-8 \
    launcher.c resource.o -o "啟動 PNSS 自動勾選.exe"
rm -f resource.o
echo "Built: $(pwd)/啟動 PNSS 自動勾選.exe"
