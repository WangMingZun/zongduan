@echo off
echo.
echo Cherry Studio C++ - 安装包创建脚本
echo ========================================
echo.
echo 注意：此脚本需要先安装 NSIS (Nullsoft Scriptable Install System)
echo 请从 https://nsis.sourceforge.io/ 下载并安装 NSIS
echo.
echo 当前目录包含：
echo - 已编译的可执行文件：build_test\Release\CherryStudioCppDemo.exe
echo - 完整的NSIS安装脚本：CherryStudioCpp-Full-Setup.nsi
echo - 项目资源文件
echo.
echo 要创建安装包，请运行：
echo   makensis "CherryStudioCpp-Full-Setup.nsi"
echo.
echo 这将生成 CherryStudioCpp-Setup.exe 安装程序。
echo.
pause