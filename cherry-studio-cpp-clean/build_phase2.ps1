# Cherry Studio C++ - Phase 2 构建与测试脚本
Write-Host "========================================" -ForegroundColor Cyan
Write-Host "Cherry Studio C++ Phase 2 Build & Test" -ForegroundColor Cyan
Write-Host "HTTP + Crypto Service" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan

$PROJECT_ROOT = $PSScriptRoot
$BUILD_DIR = Join-Path $PROJECT_ROOT "build_phase2"
$VCPKG_ROOT = $env:VCPKG_ROOT

if (-not $VCPKG_ROOT) {
    Write-Host "Error: VCPKG_ROOT environment variable not set" -ForegroundColor Red
    exit 1
}

Write-Host "`nProject Root: $PROJECT_ROOT" -ForegroundColor Yellow
Write-Host "Build Dir: $BUILD_DIR" -ForegroundColor Yellow
Write-Host "VCPKG Root: $VCPKG_ROOT`n" -ForegroundColor Yellow

# 创建或清理构建目录
if (Test-Path $BUILD_DIR) {
    Write-Host "Removing old build directory..." -ForegroundColor Yellow
    Remove-Item -Path $BUILD_DIR -Recurse -Force
}
New-Item -ItemType Directory -Path $BUILD_DIR | Out-Null
Write-Host "Created build directory" -ForegroundColor Green

Set-Location $BUILD_DIR

# CMake 配置
Write-Host "`nConfiguring with CMake..." -ForegroundColor Yellow
cmake .. `
    -DCMAKE_TOOLCHAIN_FILE="$VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake" `
    -DCMAKE_BUILD_TYPE=Release `
    -DBUILD_TESTING=ON

if ($LASTEXITCODE -ne 0) {
    Write-Host "`nCMake configuration failed!" -ForegroundColor Red
    exit 1
}
Write-Host "`nCMake configuration successful`n" -ForegroundColor Green

# 编译
Write-Host "Building project..." -ForegroundColor Yellow
cmake --build . --config Release

if ($LASTEXITCODE -ne 0) {
    Write-Host "`nBuild failed!" -ForegroundColor Red
    exit 1
}
Write-Host "`nBuild successful`n" -ForegroundColor Green

# 运行测试
Write-Host "Running Phase 2 tests..." -ForegroundColor Cyan
Write-Host "========================================`n" -ForegroundColor Cyan

$TEST_EXECUTABLE = Join-Path $BUILD_DIR "bin\tests\Release\CherryStudioCpp_Phase2_Tests.exe"
if (Test-Path $TEST_EXECUTABLE) {
    & $TEST_EXECUTABLE
    if ($LASTEXITCODE -eq 0) {
        Write-Host "`n========================================" -ForegroundColor Green
        Write-Host "✅ Phase 2 tests PASSED!" -ForegroundColor Green
        Write-Host "========================================`n" -ForegroundColor Green
    } else {
        Write-Host "`n========================================" -ForegroundColor Red
        Write-Host "❌ Phase 2 tests FAILED!" -ForegroundColor Red
        Write-Host "========================================`n" -ForegroundColor Red
        exit 1
    }
} else {
    Write-Host "Test executable not found: $TEST_EXECUTABLE" -ForegroundColor Red
    exit 1
}

Write-Host "Phase 2 completed successfully!" -ForegroundColor Green
Write-Host "`nNext step: Continue to Phase 3 - LLM Services" -ForegroundColor Cyan
