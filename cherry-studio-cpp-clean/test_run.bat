@echo off
echo.
echo Cherry Studio C++ - 运行测试脚本
echo ===============================
echo.

echo 正在测试 CherryStudioCppDemo.exe...
echo.

cd /d "d:\zongduan\cherry-studio-cpp-clean\build_test\Release"

echo 启动程序...
echo (如果程序闪退，请稍等片刻，然后检查是否有崩溃转储文件)
echo.

echo 检查当前目录的DLL依赖:
dir /b *.dll

echo.
echo 尝试运行程序:
echo (按 Ctrl+C 可以中断)
echo.

CherryStudioCppDemo.exe

echo.
echo 程序退出，退出码: %errorlevel%

echo.
echo 检查是否生成了崩溃转储文件:
if exist "crash_dump.dmp" (
    echo ✓ 发现崩溃转储文件: crash_dump.dmp
    echo 这意味着程序在运行时发生崩溃
) else (
    echo - 未发现崩溃转储文件
)

echo.
echo 检查是否生成了日志文件:
dir /b *.log *.txt 2>nul

echo.
echo 如果程序闪退，请尝试以下解决方案:
echo 1. 安装 Visual C++ Redistributable for Visual Studio 2019+
echo 2. 检查DirectX运行时是否安装完整
echo 3. 确保Windows版本至少为Windows 10 1903+
echo 4. 检查是否有杀毒软件阻止程序运行
echo 5. 尝试以管理员身份运行
echo.
pause