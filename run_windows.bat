@echo off
cd /d "%~dp0"
if not exist build mkdir build
echo Building Ashen Hours (C++ backend)...
g++ -std=c++17 -O2 -Iinclude src\main.cpp src\utils\*.cpp src\data\*.cpp src\engine\*.cpp src\systems\*.cpp src\server\*.cpp -o build\ashen_hours.exe -lws2_32
if errorlevel 1 (echo Build failed. Install MinGW-w64 g++ and retry. & pause & exit /b 1)
build\ashen_hours.exe
pause
