# 物流仓库仿真系统测试运行脚本
# 运行所有测试程序

Write-Host "==================================" -ForegroundColor Blue
Write-Host "  物流仓库仿真系统测试运行脚本" -ForegroundColor Blue
Write-Host "==================================" -ForegroundColor Blue
Write-Host ""

$ErrorActionPreference = "Stop"
$currentDir = Get-Location

# 检查环境
Write-Host "正在检查环境..." -ForegroundColor Cyan
$testDir = Join-Path $currentDir "GUI\test"
if (-not (Test-Path $testDir)) {
    Write-Host "错误：未找到测试目录，请确保您在项目根目录中运行此脚本" -ForegroundColor Red
    exit 1
}

# 检查测试脚本
$testScripts = @(
    "build_test.ps1",
    "build_vehicle_track_test.ps1",
    "build_warehouse_test.ps1"
)

foreach ($script in $testScripts) {
    $scriptPath = Join-Path $testDir $script
    if (-not (Test-Path $scriptPath)) {
        Write-Host "错误：未找到测试脚本 $script" -ForegroundColor Red
        exit 1
    }
}

# 询问用户选择
Write-Host "请选择要运行的测试：" -ForegroundColor Yellow
Write-Host "1) 运行所有测试" -ForegroundColor White
Write-Host "2) 仅运行车辆轨道测试" -ForegroundColor White
Write-Host "3) 仅运行仓库渲染测试" -ForegroundColor White
Write-Host "4) 仅运行完整GUI测试" -ForegroundColor White
Write-Host "0) 退出" -ForegroundColor White

$choice = Read-Host "请输入您的选择"

# 切换到测试目录
Set-Location $testDir

# 根据用户选择运行测试
switch ($choice) {
    "1" {
        Write-Host "将依次运行所有测试..." -ForegroundColor Yellow
        
        # 运行车辆轨道测试
        Write-Host "正在运行车辆轨道测试..." -ForegroundColor Cyan
        & .\build_vehicle_track_test.ps1
        
        # 运行仓库渲染测试
        Write-Host "正在运行仓库渲染测试..." -ForegroundColor Cyan
        & .\build_warehouse_test.ps1
        
        # 运行完整GUI测试
        Write-Host "正在运行完整GUI测试..." -ForegroundColor Cyan
        & .\build_test.ps1
    }
    "2" {
        Write-Host "正在运行车辆轨道测试..." -ForegroundColor Cyan
        & .\build_vehicle_track_test.ps1
    }
    "3" {
        Write-Host "正在运行仓库渲染测试..." -ForegroundColor Cyan
        & .\build_warehouse_test.ps1
    }
    "4" {
        Write-Host "正在运行完整GUI测试..." -ForegroundColor Cyan
        & .\build_test.ps1
    }
    "0" {
        Write-Host "退出测试程序" -ForegroundColor Yellow
        exit 0
    }
    default {
        Write-Host "无效的选择，请输入0-4之间的数字" -ForegroundColor Red
        exit 1
    }
}

# 恢复原目录
Set-Location $currentDir

Write-Host ""
Write-Host "==================================" -ForegroundColor Blue
Write-Host "  测试运行完成" -ForegroundColor Blue
Write-Host "==================================" -ForegroundColor Blue 