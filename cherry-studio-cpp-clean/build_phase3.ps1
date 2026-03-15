# Cherry Studio C++ - Phase 3 LLM Service Build & Test Script
# 稳扎稳打，逐步验证

param(
    [string]$BuildType = "Release",
    [switch]$Clean,
    [switch]$SkipTest
)

$PROJECT_ROOT = $PSScriptRoot
$BUILD_DIR = Join-Path $PROJECT_ROOT "build_phase3"
$VCPKG_ROOT = $env:VCPKG_ROOT

if (-not $VCPKG_ROOT) {
    Write-Host "❌ Error: VCPKG_ROOT environment variable not set!" -ForegroundColor Red
    exit 1
}

Write-Host "========================================" -ForegroundColor Cyan
Write-Host "Cherry Studio C++ Phase 3 Build & Test" -ForegroundColor Cyan
Write-Host "LLM Services (OpenAI/Anthropic/Gemini/etc.)" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host "Project Root: $PROJECT_ROOT"
Write-Host "Build Dir: $BUILD_DIR"
Write-Host "VCPKG Root: $VCPKG_ROOT"
Write-Host ""

# Clean build directory if requested
if ($Clean) {
    Write-Host "Cleaning build directory..." -ForegroundColor Yellow
    if (Test-Path $BUILD_DIR) {
        Remove-Item -Path $BUILD_DIR -Recurse -Force
    }
}

# Create build directory if it doesn't exist
if (-not (Test-Path $BUILD_DIR)) {
    Write-Host "Creating build directory..." -ForegroundColor Green
    New-Item -ItemType Directory -Path $BUILD_DIR | Out-Null
}

Set-Location $BUILD_DIR

# Configure with CMake
Write-Host "Configuring with CMake..." -ForegroundColor Green
cmake .. `
    -DCMAKE_TOOLCHAIN_FILE="$VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake" `
    -DCMAKE_BUILD_TYPE=$BuildType `
    -DBUILD_TESTING=ON

if ($LASTEXITCODE -ne 0) {
    Write-Host "❌ CMake configuration failed!" -ForegroundColor Red
    exit 1
}

Write-Host "CMake configuration successful" -ForegroundColor Green

# Build
Write-Host "Building project..." -ForegroundColor Green
cmake --build . --config $BuildType

if ($LASTEXITCODE -ne 0) {
    Write-Host "❌ Build failed!" -ForegroundColor Red
    exit 1
}

Write-Host "Build successful" -ForegroundColor Green

# Run tests
if (-not $SkipTest) {
    Write-Host ""
    Write-Host "========================================" -ForegroundColor Cyan
    Write-Host "Running Phase 3 tests..." -ForegroundColor Green
    Write-Host "========================================" -ForegroundColor Cyan
    
    $TEST_EXECUTABLE = Join-Path $BUILD_DIR "bin\tests\$BuildType\CherryStudioCpp_Phase3_Tests.exe"
    
    if (Test-Path $TEST_EXECUTABLE) {
        & $TEST_EXECUTABLE
        
        if ($LASTEXITCODE -eq 0) {
            Write-Host ""
            Write-Host "========================================" -ForegroundColor Green
            Write-Host "✅ Phase 3 tests PASSED!" -ForegroundColor Green
            Write-Host "========================================" -ForegroundColor Green
            Write-Host "Phase 3 completed successfully!" -ForegroundColor Green
            Write-Host "Next step: Continue to Phase 4 - AI Assistant" -ForegroundColor Cyan
        } else {
            Write-Host ""
            Write-Host "❌ Phase 3 tests FAILED!" -ForegroundColor Red
            exit $LASTEXITCODE
        }
    } else {
        Write-Host "⚠️  Test executable not found: $TEST_EXECUTABLE" -ForegroundColor Yellow
        Write-Host "Skipping tests..."
    }
}

Write-Host ""
Write-Host "Build artifacts location:" -ForegroundColor Cyan
Write-Host "  Executable: $BUILD_DIR\bin\$BuildType\CherryStudioCpp.exe" -ForegroundColor White
Write-Host "  Tests: $BUILD_DIR\bin\tests\$BuildType\" -ForegroundColor White
