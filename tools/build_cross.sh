#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p build
for dll in user32 kernel32 gdi32 bcrypt; do
  lld-link /lib /def:tools/$dll.def /machine:x64 /out:build/$dll.lib
done
for src in src/Security.cpp src/main.cpp tools/runtime.cpp; do
  clang++ --target=x86_64-pc-windows-msvc -std=c++17 -O2 -ffreestanding -fno-builtin -fno-exceptions -fno-rtti -fno-stack-protector -DCYBERGUARD_CROSS -c "$src" -o "build/$(basename "$src" .cpp).obj"
done
lld-link /subsystem:windows /entry:mainCRTStartup /nodefaultlib /machine:x64 /out:build/CyberGuard.exe build/*.obj build/*.lib
