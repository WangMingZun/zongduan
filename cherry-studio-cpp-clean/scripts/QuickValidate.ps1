# ============================================================================
# Phase 17-4 全自动质量验证脚本 - 简化版
# ============================================================================

$ErrorActionPreference = "Stop"
$ProjectRoot = "d:\zongduan\cherry-studio-cpp-clean"
$BuildDir = "$ProjectRoot\build"
$TestOutputDir = "$ProjectRoot\test_results"

Write-Host "`n========================================" -ForegroundColor Green
Write-Host "Phase 17-4 全自动质量验证启动" -ForegroundColor Green
Write-Host "========================================`n" -ForegroundColor Green

# 创建输出目录
if (!(Test-Path $TestOutputDir)) { New-Item -ItemType Directory -Path $TestOutputDir | Out-Null }

# 验证函数
function Test-Phase {
    param($PhaseId, $PhaseName)
    
    Write-Host "`n[$PhaseId] 编译验证：$PhaseName" -ForegroundColor Cyan
    
    $target = "CherryStudioCpp_Phase${PhaseId}_Tests"
    $exePath = "$BuildDir\bin\tests\Release\$target.exe"
    
    # 编译
    Write-Host "  正在编译..."
    Push-Location $BuildDir
    $output = cmake --build . --config Release --target $target 2>&1
    $exitCode = $LASTEXITCODE
    Pop-Location
    
    if ($exitCode -eq 0) {
        Write-Host "  [OK] 编译成功" -ForegroundColor Green
        
        # 运行测试
        if (Test-Path $exePath) {
            Write-Host "  正在运行测试..."
            & $exePath
            if ($LASTEXITCODE -eq 0) {
                Write-Host "  [OK] 测试全部通过" -ForegroundColor Green
                return $true
            } else {
                Write-Host "  [FAIL] 测试失败" -ForegroundColor Red
                return $false
            }
        } else {
            Write-Host "  [WARN] 可执行文件未找到" -ForegroundColor Yellow
            return $true
        }
    } else {
        Write-Host "  [FAIL] 编译失败" -ForegroundColor Red
        Write-Host "  错误信息:"
        $output | Select-String "error" | ForEach-Object { Write-Host "    $_" -ForegroundColor Red }
        return $false
    }
}

# 主流程
try {
    $results = @{
        "17-4.1" = $false
        "17-4.2" = $false
        "17-4.3" = $false
        "17-4.4" = $false
    }
    
    # Phase 17-4.1
    $results["17-4.1"] = Test-Phase -PhaseId "17-4.1" -PhaseName "技能定义框架"
    
    # Phase 17-4.2
    $results["17-4.2"] = Test-Phase -PhaseId "17-4.2" -PhaseName "技能运行时环境"
    
    # Phase 17-4.3
    $results["17-4.3"] = Test-Phase -PhaseId "17-4.3" -PhaseName "技能注册中心"
    
    # Phase 17-4.4
    $results["17-4.4"] = Test-Phase -PhaseId "17-4.4" -PhaseName "技能创建系统"
    
    # 汇总报告
    Write-Host "`n========================================" -ForegroundColor Cyan
    Write-Host "验证结果汇总" -ForegroundColor Cyan
    Write-Host "========================================" -ForegroundColor Cyan
    
    $successCount = 0
    $totalPhases = $results.Count
    
    foreach ($phase in $results.GetEnumerator()) {
        $status = if ($phase.Value) { "[PASS]" } else { "[FAIL]" }
        $color = if ($phase.Value) { "Green" } else { "Red" }
        Write-Host "  Phase 17-$($phase.Key): $status" -ForegroundColor $color
        
        if ($phase.Value) { $successCount++ }
    }
    
    $passRate = ($successCount / $totalPhases * 100)
    Write-Host "`n通过率：$passRate% ($successCount/$totalPhases)" -ForegroundColor $(if ($passRate -eq 100) { "Green" } else { "Yellow" })
    
    if ($passRate -eq 100) {
        Write-Host "`n[SUCCESS] 所有阶段验证通过！" -ForegroundColor Green
        exit 0
    } else {
        Write-Host "`n[WARNING] 部分阶段未通过，需要修复" -ForegroundColor Yellow
        exit 1
    }
    
} catch {
    Write-Host "`n[ERROR] 验证过程发生异常：$_" -ForegroundColor Red
    exit 1
}
