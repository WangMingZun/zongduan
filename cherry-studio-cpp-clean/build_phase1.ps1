# Cherry Studio C++ - Phase 1 构建脚本
# 用于验证基础设施层是否可正确编译

Write-Host "========================================" -ForegroundColor Cyan
Write-Host "Cherry Studio C++ Phase 1 Build" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

# 设置变量
$PROJECT_ROOT = $PSScriptRoot
$BUILD_DIR = Join-Path $PROJECT_ROOT "build_phase1"
$VCPKG_ROOT = $env:VCPKG_ROOT

if (-not $VCPKG_ROOT) {
    Write-Host "Error: VCPKG_ROOT environment variable not set" -ForegroundColor Red
    Write-Host "Please install vcpkg and set VCPKG_ROOT environment variable" -ForegroundColor Yellow
    exit 1
}

Write-Host "Project Root: $PROJECT_ROOT" -ForegroundColor Green
Write-Host "Build Dir: $BUILD_DIR" -ForegroundColor Green
Write-Host "VCPKG Root: $VCPKG_ROOT" -ForegroundColor Green
Write-Host ""

# 创建构建目录
if (Test-Path $BUILD_DIR) {
    Write-Host "Removing old build directory..." -ForegroundColor Yellow
    Remove-Item -Recurse -Force $BUILD_DIR
}

New-Item -ItemType Directory -Path $BUILD_DIR | Out-Null
Write-Host "Created build directory" -ForegroundColor Green

# 进入构建目录
Set-Location $BUILD_DIR

# CMake 配置
Write-Host "`nConfiguring with CMake..." -ForegroundColor Cyan
cmake .. `
    -DCMAKE_TOOLCHAIN_FILE="$VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake" `
    -DCMAKE_BUILD_TYPE=Release `
    -DBUILD_TESTING=OFF

if ($LASTEXITCODE -ne 0) {
    Write-Host "CMake configuration failed!" -ForegroundColor Red
    exit 1
}

Write-Host "CMake configuration successful" -ForegroundColor Green

# 编译
Write-Host "`nBuilding project..." -ForegroundColor Cyan
cmake --build . --config Release

if ($LASTEXITCODE -ne 0) {
    Write-Host "Build failed!" -ForegroundColor Red
    exit 1
}

Write-Host "`n========================================" -ForegroundColor Cyan
Write-Host "Phase 1 Build Successful!" -ForegroundColor Green
Write-Host "========================================" -ForegroundColor Cyan

# 显示生成的文件
$EXE_PATH = Join-Path $BUILD_DIR "bin\Release\CherryStudioCpp.exe"
if (Test-Path $EXE_PATH) {
    Write-Host "`nGenerated executable:" -ForegroundColor Green
    Write-Host "  $EXE_PATH" -ForegroundColor White
    
    $FILE_SIZE = (Get-Item $EXE_PATH).Length / 1MB
    Write-Host "  Size: {0:N2} MB" -f $FILE_SIZE -ForegroundColor White
} else {
    Write-Host "Warning: Executable not found at expected location" -ForegroundColor Yellow
}

Write-Host ""
Write-Host "To run the application:" -ForegroundColor Cyan
Write-Host "  cd $BUILD_DIR" -ForegroundColor White
Write-Host "  .\bin\Release\CherryStudioCpp.exe" -ForegroundColor White
Write-Host ""
