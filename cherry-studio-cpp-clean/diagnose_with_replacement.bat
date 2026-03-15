@echo off
echo.
echo Cherry Studio C++ - 闪退诊断测试
echo ================================
echo.

echo 步骤 1: 替换main.cpp文件
echo ------------------------
cd /d "d:\zongduan\cherry-studio-cpp-clean"

if exist "src\main_diagnostic.cpp" (
    echo ✓ 找到诊断版main文件
) else (
    echo ! 未找到诊断版main文件
    pause
    exit /b 1
)

echo 创建备份...
copy "src\main.cpp" "src\main.cpp.bak" >nul

echo 替换为诊断版...
copy "src\main_diagnostic.cpp" "src\main.cpp" >nul

echo.

echo 步骤 2: 重新编译（如果构建系统可用）
echo ----------------------------------
echo 注意：如果以下命令失败，说明您需要安装Visual Studio C++工具链
echo.

if exist "build_test" (
    echo 发现build_test目录，尝试重新编译...
    cd build_test
    if exist "CherryStudioCppDemo.sln" (
        echo 项目文件存在，需要使用Visual Studio重新编译
        echo 请在Visual Studio中打开: d:\zongduan\cherry-studio-cpp-clean\build_test\CherryStudioCppDemo.sln
        echo 并重新生成解决方案
    ) else (
        echo 项目文件不存在，需要重新运行CMake
    )
    cd ..
) else (
    echo build_test目录不存在
)

echo.
echo 步骤 3: 检查是否生成了诊断日志
echo ----------------------------
echo 运行程序后，检查以下文件:
echo - d:\zongduan\cherry-studio-cpp-clean\build_test\Release\startup_debug.log
echo - d:\zongduan\cherry-studio-cpp-clean\build_test\Release\crash_dump.dmp
echo.

echo 诊断版main.cpp已创建，包含详细的错误记录功能。
echo 请按照ONE_CLICK_INSTALL_GUIDE.txt指南重新编译项目，
echo 或使用Visual Studio直接编译以查看详细错误信息。
echo.

pause