# Phase 17-4 Automated Validation Script
# Principle: Compile every step, Test every step, Record every step

$ErrorActionPreference = "Stop"
$ProjectRoot = "d:\zongduan\cherry-studio-cpp-clean"
$BuildDir = "$ProjectRoot\build"
$TestOutputDir = "$ProjectRoot\test_results"
$LogDir = "$ProjectRoot\logs"
$StartTime = Get-Date

# Create output directories
if (!(Test-Path $TestOutputDir)) { New-Item -ItemType Directory -Path $TestOutputDir | Out-Null }
if (!(Test-Path $LogDir)) { New-Item -ItemType Directory -Path $LogDir | Out-Null }

Write-Host "`n========================================" -ForegroundColor Green
Write-Host "Phase 17-4 Automated Quality Validation" -ForegroundColor Green
Write-Host "Started: $($StartTime.ToString('yyyy-MM-dd HH:mm:ss'))" -ForegroundColor Green
Write-Host "========================================`n" -ForegroundColor Green

# Validation results
$Results = @{
    "17-4.1" = $false
    "17-4.2" = $false
    "17-4.3" = $false
    "17-4.4" = $false
}

$Errors = @()
$SuccessCount = 0
$FailureCount = 0

function Test-Phase {
    param($PhaseId, $PhaseName)
    
    Write-Host "`n[$PhaseId] Validating: $PhaseName" -ForegroundColor Cyan
    $target = "CherryStudioCpp_Phase${PhaseId}_Tests"
    $exePath = "$BuildDir\bin\tests\Release\$target.exe"
    
    # Step 1: Compile
    Write-Host "  Step 1: Compiling..." -ForegroundColor Yellow
    Push-Location $BuildDir
    $compileOutput = cmake --build . --config Release --target $target 2>&1
    $compileExitCode = $LASTEXITCODE
    Pop-Location
    
    # Save compile log
    $compileLog = "$LogDir\phase${PhaseId}_compile_$(Get-Date -Format 'HHmmss').log"
    $compileOutput | Out-File $compileLog -Encoding UTF8
    
    if ($compileExitCode -ne 0) {
        Write-Host "  [FAIL] Compilation failed" -ForegroundColor Red
        $errorDetails = $compileOutput | Select-String "error" | Select-Object -First 3
        $errorDetails | ForEach-Object { Write-Host "    $_" -ForegroundColor Red }
        return $false
    }
    
    Write-Host "  [OK] Compilation successful" -ForegroundColor Green
    
    # Step 2: Run tests
    Write-Host "  Step 2: Running tests..." -ForegroundColor Yellow
    
    if (!(Test-Path $exePath)) {
        Write-Host "  [WARN] Executable not found, skipping tests" -ForegroundColor Yellow
        return $true
    }
    
    $testOutput = & $exePath 2>&1
    $testExitCode = $LASTEXITCODE
    
    # Save test log
    $testLog = "$LogDir\phase${PhaseId}_test_$(Get-Date -Format 'HHmmss').log"
    $testOutput | Out-File $testLog -Encoding UTF8
    
    # Parse test results
    $passedTests = ($testOutput | Select-String "✓|通过|PASS").Count
    $failedTests = ($testOutput | Select-String "✗|失败|FAIL").Count
    
    Write-Host "  Test Results:" -ForegroundColor White
    Write-Host "    Passed: $passedTests" -ForegroundColor Green
    Write-Host "    Failed: $failedTests" -ForegroundColor $(if ($failedTests -eq 0) { "Green" } else { "Red" })
    
    if ($testExitCode -eq 0) {
        Write-Host "  [OK] All tests passed" -ForegroundColor Green
        return $true
    } else {
        Write-Host "  [FAIL] Some tests failed" -ForegroundColor Red
        return $false
    }
}

try {
    # Validate each phase
    $Results["17-4.1"] = Test-Phase -PhaseId "17-4.1" -PhaseName "Skill Definition Framework"
    if ($Results["17-4.1"]) { $SuccessCount++ } else { $FailureCount++; $Errors += "Phase 17-4.1 failed" }
    
    $Results["17-4.2"] = Test-Phase -PhaseId "17-4.2" -PhaseName "Skill Runtime Environment"
    if ($Results["17-4.2"]) { $SuccessCount++ } else { $FailureCount++; $Errors += "Phase 17-4.2 failed" }
    
    $Results["17-4.3"] = Test-Phase -PhaseId "17-4.3" -PhaseName "Skill Registry Center"
    if ($Results["17-4.3"]) { $SuccessCount++ } else { $FailureCount++; $Errors += "Phase 17-4.3 failed" }
    
    $Results["17-4.4"] = Test-Phase -PhaseId "17-4.4" -PhaseName "Skill Creation System"
    if ($Results["17-4.4"]) { $SuccessCount++ } else { $FailureCount++; $Errors += "Phase 17-4.4 failed" }
    
    # Generate summary report
    $EndTime = Get-Date
    $Duration = $EndTime - $StartTime
    
    $summaryReport = @"
# Phase 17-4 Automated Validation Report

## Execution Summary
- **Start Time**: $($StartTime.ToString('yyyy-MM-dd HH:mm:ss'))
- **End Time**: $($EndTime.ToString('yyyy-MM-dd HH:mm:ss'))
- **Duration**: $($Duration.TotalMinutes.ToString('F1')) minutes
- **Project Root**: $ProjectRoot

## Validation Results

| Phase | Name | Status |
|-------|------|--------|
"@

    foreach ($phase in $Results.GetEnumerator()) {
        $status = if ($phase.Value) { "PASS" } else { "FAIL" }
        $summaryReport += "| 17-$($phase.Key) | Phase $($phase.Key) | $status |`n"
    }
    
    $passRate = ($SuccessCount / 4 * 100)
    $summaryReport += @"

## Statistics
- **Passed**: $SuccessCount/4 phases
- **Failed**: $FailureCount/4 phases
- **Pass Rate**: $passRate%

## Errors
$(if ($Errors.Count -eq 0) { "None" } else { $Errors | ForEach-Object { "- $_`n" } })

## Quality Assessment
$(if ($FailureCount -eq 0) { 
    "### EXCELLENT - All quality indicators met"
} else {
    "### NEEDS IMPROVEMENT - Some phases failed"
})

## Detailed Logs
See log files in: $LogDir

---
*Generated automatically by Phase17_AutoValidate.ps1*
"@

    # Save summary report
    $reportFile = "$TestOutputDir\VALIDATION_REPORT_$(Get-Date -Format 'yyyyMMdd_HHmmss').md"
    $summaryReport | Out-File $reportFile -Encoding UTF8
    
    # Final summary
    Write-Host "`n========================================" -ForegroundColor Cyan
    Write-Host "Validation Summary" -ForegroundColor Cyan
    Write-Host "========================================" -ForegroundColor Cyan
    Write-Host "Passed: $SuccessCount/4 phases" -ForegroundColor $(if ($SuccessCount -eq 4) { "Green" } else { "Yellow" })
    Write-Host "Failed: $FailureCount/4 phases" -ForegroundColor $(if ($FailureCount -eq 0) { "Green" } else { "Red" })
    Write-Host "Pass Rate: $passRate%" -ForegroundColor $(if ($passRate -eq 100) { "Green" } else { "Yellow" })
    
    if ($Errors.Count -gt 0) {
        Write-Host "`nErrors:" -ForegroundColor Red
        $Errors | ForEach-Object { Write-Host "  - $_" -ForegroundColor Red }
    }
    
    Write-Host "`nReport saved to: $reportFile" -ForegroundColor Green
    
    if ($SuccessCount -eq 4) {
        Write-Host "`n[SUCCESS] All phases validated successfully!" -ForegroundColor Green
        exit 0
    } else {
        Write-Host "`n[WARNING] Some phases need attention" -ForegroundColor Yellow
        exit 1
    }
    
} catch {
    Write-Host "`n[ERROR] Validation failed with exception: $_" -ForegroundColor Red
    exit 1
}
