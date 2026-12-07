@echo off
cd /d "%~dp0"
if not exist build mkdir build
cl /nologo /std:c++17 /EHsc /W4 /O2 /MT src\main.cpp src\Security.cpp /Fe:build\CyberGuard.exe /link /SUBSYSTEM:WINDOWS user32.lib gdi32.lib bcrypt.lib
if errorlevel 1 exit /b 1
echo Built build\CyberGuard.exe
