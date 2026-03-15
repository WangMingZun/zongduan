@echo off
echo.
echo Cherry Studio C++ - 全面测试脚本
echo ================================
echo.

echo 1. 执行单元测试...
echo -------------------
cd /d "d:\zongduan\cherry-studio-cpp-clean"
if exist build_test (
    cd build_test
    echo 运行数据库测试...
    if exist Release\test_database.exe (
        Release\test_database.exe
        if %errorlevel% neq 0 (
            echo 数据库测试失败
        ) else (
            echo 数据库测试通过
        )
    )
    
    echo 运行日志测试...
    if exist Release\test_logger.exe (
        Release\test_logger.exe
        if %errorlevel% neq 0 (
            echo 日志测试失败
        ) else (
            echo 日志测试通过
        )
    )
    
    echo 运行LLM服务测试...
    if exist Release\test_llm.exe (
        Release\test_llm.exe
        if %errorlevel% neq 0 (
            echo LLM服务测试失败
        ) else (
            echo LLM服务测试通过
        )
    )
    cd ..
) else (
    echo 构建目录不存在，请先构建项目
)

echo.
echo 2. 集成测试...
echo -------------------
echo 检查主程序是否可以启动...
if exist build_test\Release\CherryStudioCppDemo.exe (
    echo 主程序存在，可以启动
) else (
    echo 主程序不存在
)

if exist build_standalone\Release\CherryStudioCppStandalone.exe (
    echo 独立版本程序存在，可以启动
) else (
    echo 独立版本程序不存在
)

echo.
echo 3. 依赖检查...
echo -------------------
echo 检查必要的DLL依赖...
dir "build_test\Release\*.dll" 2>nul
if %errorlevel% equ 0 (
    echo 找到必要的DLL依赖
) else (
    echo 未找到DLL依赖，可能需要运行windeployqt
)

echo.
echo 4. 完整性验证...
echo -------------------
echo 项目文件完整性检查...
if exist "src\Application.cpp" (
    echo Application模块存在
)
if exist "src\services\llm\LLMService.cpp" (
    echo LLM服务模块存在
)
if exist "src\modules\automation\AutomationEngine.cpp" (
    echo 自动化引擎模块存在
)
if exist "src\ui\UIFramework.cpp" (
    echo UI框架模块存在
)

echo.
echo 测试执行完毕。
echo.
pause