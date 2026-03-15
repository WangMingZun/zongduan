@echo off
echo.
echo Cherry Studio C++ - 闪退问题诊断脚本
echo ====================================
echo.

echo 检查可执行文件是否存在缺失的DLL依赖...
echo.

echo 检查 CherryStudioCppDemo.exe...
echo.
echo 使用Dependency Walker或类似工具检查依赖:
echo - 请下载并运行 Dependency Walker (depends.exe)
echo - 打开 d:\zongduan\cherry-studio-cpp-clean\build_test\Release\CherryStudioCppDemo.exe
echo - 查看是否有红色标记的缺失DLL
echo.

echo 检查已知的依赖DLL:
echo.
cd /d "d:\zongduan\cherry-studio-cpp-clean\build_test\Release"
dir /b *.dll

echo.
echo 检查系统路径是否包含必要的Visual C++运行时:
echo.
where vcruntime140.dll >nul 2>&1
if %errorlevel% equ 0 (
    echo ✓ vcruntime140.dll 在系统路径中
) else (
    echo ! vcruntime140.dll 未在系统路径中
)

where msvcp140.dll >nul 2>&1
if %errorlevel% equ 0 (
    echo ✓ msvcp140.dll 在系统路径中
) else (
    echo ! msvcp140.dll 未在系统路径中
)

echo.
echo 检查运行时库设置:
echo - 如果程序是用静态链接编译的，不需要额外的Visual C++运行时
echo - 如果是动态链接，则需要安装 Visual C++ Redistributable
echo.

echo 建议的解决步骤:
echo 1. 安装 Visual C++ Redistributable for Visual Studio 2019+ 
echo    (从Microsoft官网下载 vcredist_x64.exe)
echo 2. 或者重新编译项目，使用静态链接 (/MT 而不是 /MD)
echo 3. 使用Dependency Walker检查具体缺失的DLL
echo 4. 确保所有必要的DLL都与可执行文件在同一目录
echo.
echo 闪退可能原因:
echo - 缺少Visual C++运行时库
echo - 缺少必要的依赖DLL (SQLite, Tesseract, OpenSSL等)
echo - 缺少DirectX运行时组件
echo - 缺少Windows SDK组件
echo.
pause