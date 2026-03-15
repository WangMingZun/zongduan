@echo off
REM 编译并运行 Phase 17-4.1 技能基础测试
REM 简化版，仅测试核心框架

set VCPKG_ROOT=d:\zongduan\vcpkg
set PATH=%VCPKG_ROOT%;%PATH%

echo ========================================
echo Phase 17-4.1 技能框架快速测试
echo ========================================
echo.

REM 创建临时构建目录
if exist build_phase17_test rmdir /s /q build_phase17_test
mkdir build_phase17_test
cd build_phase17_test

REM 配置 CMake
echo 正在配置 CMake...
cmake -G "Visual Studio 17 2022" ^
    -DCMAKE_TOOLCHAIN_FILE="%VCPKG_ROOT%/scripts/buildsystems/vcpkg.cmake" ^
    ..\test_build > configure.log 2>&1

if errorlevel 1 (
    echo CMake 配置失败！查看 configure.log 了解详情
    type configure.log
    cd ..
    exit /b 1
)

echo CMake 配置成功!
echo.

REM 编译
echo 正在编译...
cmake --build . --config Release > build.log 2>&1

if errorlevel 1 (
    echo 编译失败！查看 build.log 了解详情
    type build.log | findstr /C:"error"
    cd ..
    exit /b 1
)

echo 编译成功!
echo.

REM 运行测试
echo 正在运行测试...
echo.
if exist Release\test_skill_basic.exe (
    Release\test_skill_basic.exe
    if errorlevel 1 (
        echo.
        echo 测试失败!
        cd ..
        exit /b 1
    )
) else (
    echo 未找到测试可执行文件
    cd ..
    exit /b 1
)

cd ..
echo.
echo ========================================
echo 所有测试通过!
echo ========================================
