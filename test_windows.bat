@echo off
cd /d "%~dp0"
if not exist build mkdir build
cl /nologo /std:c++17 /EHsc /W4 /O2 /MT src\Security.cpp tests\TestCases.cpp /Fe:build\core_tests.exe /link bcrypt.lib
if errorlevel 1 exit /b 1
build\core_tests.exe
exit /b %errorlevel%
