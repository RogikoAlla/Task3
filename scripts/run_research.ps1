# Запускает все 10 серий исследования подряд.
param(
    [string]$Exe = ".\build\ga_life.exe",
    [string]$OutDir = ".\results",
    [int]$Runs = 10,
    [int]$Width = 50,
    [int]$Height = 50,
    [int]$Steps = 100,
    [int]$Population = 100,
    [int]$Stagnation = 50
)

$ErrorActionPreference = "Stop"
$seriesScript = Join-Path $PSScriptRoot "run_series.ps1"

for ($series = 0; $series -le 9; $series++) {
    & $seriesScript -Series $series -Exe $Exe -OutDir $OutDir -Runs $Runs `
        -Width $Width -Height $Height -Steps $Steps -Population $Population -Stagnation $Stagnation
}
