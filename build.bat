@echo off
chcp 65001 >nul
echo ========================================
echo     HID 游戏控制器测试程序构建脚本
echo ========================================
echo.

REM 检查是否存在必要的文件
if not exist "include\hidapi.h" (
    echo 错误: 找不到 include\hidapi.h 文件
    echo 请确保 hidapi 头文件在 include 目录中
    pause
    exit /b 1
)

if not exist "x64\hidapi.lib" (
    echo 错误: 找不到 x64\hidapi.lib 文件
    echo 请确保 hidapi 库文件在 x64 目录中
    pause
    exit /b 1
)

if not exist "x64\hidapi.dll" (
    echo 错误: 找不到 x64\hidapi.dll 文件
    echo 请确保 hidapi 动态库在 x64 目录中
    pause
    exit /b 1
)

echo 检查必要文件... 完成
echo.

REM 创建构建目录
if not exist "build" (
    echo 创建构建目录...
    mkdir build
)

cd build

echo 配置 CMake 项目...
cmake .. -A x64
if %errorlevel% neq 0 (
    echo CMake 配置失败！
    cd ..
    pause
    exit /b 1
)

echo.
echo 编译项目...
cmake --build . --config Release
if %errorlevel% neq 0 (
    echo 编译失败！
    cd ..
    pause
    exit /b 1
)

cd ..

echo.
echo ========================================
echo 编译成功！
echo ========================================
echo 可执行文件位置: build\Release\HIDapi_Test.exe
echo hidapi.dll 已自动复制到输出目录
echo.
echo 现在可以运行程序测试您的游戏控制器了！
echo.
pause
