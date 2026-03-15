# Phase 17-4 Validation Execution Plan
# Execute: Step-by-step with full documentation

Write-Host "`n========================================" -ForegroundColor Green
Write-Host "Phase 17-4 Step-by-Step Validation" -ForegroundColor Green
Write-Host "========================================`n" -ForegroundColor Green

$BuildDir = "d:\zongduan\cherry-studio-cpp-clean\build"
$TestDir = "$BuildDir\bin\tests\Release"
$LogDir = "d:\zongduan\cherry-studio-cpp-clean\logs"
$ReportDir = "d:\zongduan\cherry-studio-cpp-clean\test_results"

# Ensure directories exist
if (!(Test-Path $LogDir)) { New-Item -ItemType Directory -Path $LogDir | Out-Null }
if (!(Test-Path $ReportDir)) { New-Item -ItemType Directory -Path $ReportDir | Out-Null }

$Results = @{}
$StartTime = Get-Date

# Function to validate a phase
function Invoke-ValidatePhase {
    param($PhaseId, $PhaseName, $ExpectedTests)
    
    Write-Host "`n[$PhaseId] $PhaseName" -ForegroundColor Cyan
    Write-Host "  $($('-'*60))" -ForegroundColor Gray
    
    # Find the test executable
    $exeName = "CherryStudioCpp_Phase${PhaseId}_Tests.exe"
    $exePath = "$TestDir\$exeName"
    
    if (Test-Path $exePath) {
        Write-Host "  [OK] Found: $exeName" -ForegroundColor Green
        
        # Run tests
        Write-Host "  Running tests..." -ForegroundColor Yellow
        $output = & $exePath 2>&1
        $exitCode = $LASTEXITCODE
        
        # Save log
        $logFile = "$LogDir\phase${PhaseId}_test_$(Get-Date -Format 'yyyyMMdd_HHmmss').log"
        $output | Out-File $logFile -Encoding UTF8
        
        # Count passed/failed
        $passed = ($output | Select-String "✓|通过").Count
        $failed = ($output | Select-String "✗|失败").Count
        
        Write-Host "  Results:" -ForegroundColor White
        Write-Host "    Passed: $passed / $ExpectedTests" -ForegroundColor $(if ($passed -eq $ExpectedTests) { "Green" } else { "Yellow" })
        Write-Host "    Failed: $failed" -ForegroundColor $(if ($failed -eq 0) { "Green" } else { "Red" })
        
        if ($exitCode -eq 0) {
            Write-Host "  [PASS] All tests passed" -ForegroundColor Green
            return $true
        } else {
            Write-Host "  [FAIL] Some tests failed" -ForegroundColor Red
            return $false
        }
    } else {
        Write-Host "  [MISSING] Executable not found: $exeName" -ForegroundColor Red
        Write-Host "  Status: Needs compilation" -ForegroundColor Yellow
        return $false
    }
}

try {
    # Validate each phase
    $Results["17-4.1"] = Invoke-ValidatePhase -PhaseId "17_Skill" -PhaseName "Skill Definition Framework" -ExpectedTests 9
    $Results["17-4.2"] = Invoke-ValidatePhase -PhaseId "17_Runtime" -PhaseName "Skill Runtime Environment" -ExpectedTests 10
    $Results["17-4.3"] = Invoke-ValidatePhase -PhaseId "17_Registry" -PhaseName "Skill Registry Center" -ExpectedTests 10
    $Results["17-4.4"] = Invoke-ValidatePhase -PhaseId "17_Builder" -PhaseName "Skill Creation System" -ExpectedTests 8
    
    # Generate summary
    $EndTime = Get-Date
    $Duration = $EndTime - $StartTime
    
    $passCount = ($Results.Values | Where-Object { $_ }).Count
    $totalCount = $Results.Count
    $passRate = ($passCount / $totalCount * 100)
    
    # Create final report
    $report = @"
# Phase 17-4 Validation Report

## Executive Summary
- **Execution Time**: $($StartTime.ToString('yyyy-MM-dd HH:mm:ss'))
- **Duration**: $($Duration.TotalMinutes.ToString('F1')) minutes
- **Phases Validated**: $passCount/$totalCount
- **Pass Rate**: $passRate%

## Detailed Results

"@

    foreach ($phase in $Results.GetEnumerator()) {
        $status = if ($phase.Value) { "PASS" } else { "FAIL" }
        $report += "### Phase 17-$($phase.Key): $status`n`n"
    }
    
    $report += @"

## Quality Assessment
$(if ($passCount -eq $totalCount) { 
    "✅ **EXCELLENT** - All phases validated successfully"
} elseif ($passCount -gt 0) {
    "⚠️ **NEEDS ATTENTION** - $passCount/$totalCount phases passed"
} else {
    "❌ **CRITICAL** - No phases validated"
})

## Next Steps
$(if ($passCount -lt $totalCount) {
    "- Compile and validate failed phases"
    "- Fix any issues found"
    "- Re-run validation"
} else {
    "- All phases complete"
    "- Proceed to integration testing"
})

---
*Generated: $($EndTime.ToString('yyyy-MM-dd HH:mm:ss'))*
"@

    # Save report
    $reportFile = "$ReportDir\FINAL_VALIDATION_$(Get-Date -Format 'yyyyMMdd_HHmmss').md"
    $report | Out-File $reportFile -Encoding UTF8
    
    # Final summary
    Write-Host "`n========================================" -ForegroundColor Cyan
    Write-Host "Validation Complete" -ForegroundColor Cyan
    Write-Host "========================================" -ForegroundColor Cyan
    Write-Host "Passed: $passCount/$totalCount phases" -ForegroundColor $(if ($passCount -eq $totalCount) { "Green" } else { "Yellow" })
    Write-Host "Pass Rate: $passRate%" -ForegroundColor $(if ($passRate -eq 100) { "Green" } else { "Yellow" })
    Write-Host "`nReport: $reportFile" -ForegroundColor Green
    
    if ($passCount -eq $totalCount) {
        Write-Host "`n[SUCCESS] All validations passed!" -ForegroundColor Green
        exit 0
    } else {
        Write-Host "`n[WARNING] Some validations need attention" -ForegroundColor Yellow
        exit 1
    }
    
} catch {
    Write-Host "`n[ERROR] Validation failed: $_" -ForegroundColor Red
    exit 1
}
