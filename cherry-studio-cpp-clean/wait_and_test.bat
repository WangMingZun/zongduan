@echo off
REM 监控编译进度并运行测试

set TEST_EXE=build\bin\tests\Release\CherryStudioCpp_Phase17_SkillTests.exe

:wait_loop
timeout /t 30 /nobreak >nul
if exist "%TEST_EXE%" (
    echo ========================================
    echo 编译完成！正在运行测试...
    echo ========================================
    echo.
    "%TEST_EXE%"
    if errorlevel 1 (
        echo.
        echo ========================================
        echo 测试失败！
        echo ========================================
        exit /b 1
    ) else (
        echo.
        echo ========================================
        echo 所有测试通过！
        echo ========================================
        exit /b 0
    )
) else (
    echo [%TIME%] 仍在编译中，等待...
    goto wait_loop
)
