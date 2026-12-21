# Запускает одну серию: несколько прогонов ГА с одним и тем же Pmut.
param(
    [Parameter(Mandatory = $true)]
    [int]$Series,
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

if ($Series -lt 0 -or $Series -gt 9) {
    throw "Параметр Series должен быть от 0 до 9"
}
if (-not (Test-Path $Exe)) {
    throw "Не найден исполняемый файл $Exe"
}

New-Item -ItemType Directory -Force -Path $OutDir | Out-Null
$pmut = 0.0004 * [math]::Pow(1.5, $Series)  # Pmut(i) = 0.0004 * 1.5^i
$csvPath = Join-Path $OutDir ("series_{0}.csv" -f $Series)
"run,seconds,criterion" | Set-Content -Encoding ascii $csvPath

for ($run = 1; $run -le $Runs; $run++) {
    $args = @(
        "--series", $Series,
        "--run", $run,
        "--pmut", $pmut.ToString([cultureinfo]::InvariantCulture),
        "--width", $Width,
        "--height", $Height,
        "--steps", $Steps,
        "--population", $Population,
        "--stagnation", $Stagnation,
        "--outdir", $OutDir
    )
    $timer = [System.Diagnostics.Stopwatch]::StartNew()  # время меряет сценарий
    $criterion = & $Exe @args
    $timer.Stop()
    if ($LASTEXITCODE -ne 0) {
        throw "Запуск series=$Series run=$run завершился с ошибкой"
    }
    $seconds = $timer.Elapsed.TotalSeconds.ToString("0.000", [cultureinfo]::InvariantCulture)
    $line = "{0},{1},{2}" -f $run, $seconds, ($criterion | Select-Object -Last 1)
    Add-Content -Encoding ascii $csvPath $line
    Write-Host ("series={0} run={1} seconds={2} criterion={3}" -f $Series, $run, $seconds, $criterion)
}
