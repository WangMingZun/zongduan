@echo off
echo.
echo Cherry Studio C++ - 打包部署脚本
echo ================================
echo.

echo 步骤 1: 检查Qt环境...
echo -------------------
where windeployqt >nul 2>&1
if %errorlevel% neq 0 (
    echo 错误: 未找到 windeployqt 工具
    echo 请确保已安装Qt并将其bin目录添加到PATH环境变量
    echo 通常位于: C:\Qt\5.15.2\msvc2019_64\bin 或类似路径
    echo.
    pause
    exit /b 1
) else (
    echo ✓ windeployqt 工具已找到
)

echo.
echo 步骤 2: 处理可执行文件依赖...
echo ---------------------------
cd /d "d:\zongduan\cherry-studio-cpp-clean\build_test\Release"

echo 正在运行 windeployqt 处理依赖...
windeployqt CherryStudioCppDemo.exe --release --no-patchqt --dir "d:\zongduan\cherry-studio-cpp-clean\build_test\Release\qt-deps"

if %errorlevel% neq 0 (
    echo 警告: windeployqt 可能未找到Qt依赖 (如果项目使用纯Win32则正常)
) else (
    echo ✓ windeployqt 处理完成
)

echo.
echo 步骤 3: 检查其他必要依赖...
echo -------------------------
echo 检查Visual C++运行时依赖...
if exist "sqlite3.dll" (
    echo ✓ sqlite3.dll 已存在
) else (
    echo ! sqlite3.dll 不存在
)

if exist "tesseract53.dll" (
    echo ✓ tesseract53.dll 已存在
) else (
    echo ! tesseract53.dll 不存在
)

if exist "libcrypto-3-x64.dll" (
    echo ✓ libcrypto-3-x64.dll 已存在
) else (
    echo ! libcrypto-3-x64.dll 不存在
)

echo.
echo 步骤 4: 准备Inno Setup打包...
echo ---------------------------
cd /d "d:\zongduan\cherry-studio-cpp-clean"

echo 检查Inno Setup...
where iscc >nul 2>&1
if %errorlevel% neq 0 (
    echo 警告: 未找到 Inno Setup 编译器 (iscc)
    echo 请从 https://jrsoftware.org/isinfo.php 下载并安装 Inno Setup
    echo.
    echo 您可以手动运行以下命令创建安装包:
    echo iscc "CherryStudioCpp.iss"
    echo.
) else (
    echo ✓ Inno Setup 已找到
    echo 正在编译安装包...
    iscc "CherryStudioCpp.iss"
    if %errorlevel% eq 0 (
        echo ✓ 安装包创建成功！
        echo 请检查当前目录下的 CherryStudioCpp-Setup.exe 文件
    ) else (
        echo 错误: Inno Setup 编译失败
    )
)

echo.
echo 步骤 5: 打包完成总结
echo ------------------
echo 所有打包步骤已完成！
echo.
echo 打包输出位置:
echo - 可执行文件: d:\zongduan\cherry-studio-cpp-clean\build_test\Release
echo - 依赖文件: d:\zongduan\cherry-studio-cpp-clean\build_test\Release\qt-deps
echo - 安装包: d:\zongduan\cherry-studio-cpp-clean\CherryStudioCpp-Setup.exe
echo.
echo 如果需要为安装包添加数字签名，请运行:
echo signtool sign /a /v /fd SHA256 /t http://timestamp.digicert.com "CherryStudioCpp-Setup.exe"
echo.
echo 按任意键退出...
pause >nul