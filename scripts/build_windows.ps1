$ErrorActionPreference = "Stop"

Write-Host "Checking required tools..." -ForegroundColor Cyan
foreach ($tool in @("cmake", "git", "g++")) {
    if (-not (Get-Command $tool -ErrorAction SilentlyContinue)) {
        throw "$tool was not found in PATH. Install it and reopen VS Code."
    }
}

$projectRoot = Split-Path -Parent $PSScriptRoot
Set-Location $projectRoot

if (Test-Path "build") {
    Write-Host "Removing the previous build directory..." -ForegroundColor Yellow
    Remove-Item -Recurse -Force "build"
}

Write-Host "Configuring project and downloading SFML 3.1.0..." -ForegroundColor Cyan
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
if ($LASTEXITCODE -ne 0) { throw "CMake configuration failed." }

Write-Host "Building visualizer, CLI, and tests..." -ForegroundColor Cyan
cmake --build build --parallel 4
if ($LASTEXITCODE -ne 0) { throw "Compilation failed." }

Write-Host "Running automated tests..." -ForegroundColor Cyan
ctest --test-dir build --output-on-failure
if ($LASTEXITCODE -ne 0) { throw "Automated tests failed." }

# Copy runtime DLLs from the exact MinGW installation used by g++.
# The project statically links libgcc/libstdc++, but copying any remaining
# runtime DLL keeps Windows from finding an incompatible DLL elsewhere in PATH.
$compilerPath = (Get-Command g++).Source
$compilerBin = Split-Path -Parent $compilerPath
$outputDir = Join-Path $projectRoot "build\bin"

foreach ($pattern in @("libwinpthread-1.dll", "libgcc_s_*.dll", "libstdc++-6.dll")) {
    Get-ChildItem -Path $compilerBin -Filter $pattern -ErrorAction SilentlyContinue |
        ForEach-Object {
            Copy-Item $_.FullName -Destination $outputDir -Force
        }
}

Write-Host "" 
Write-Host "Build and tests completed successfully." -ForegroundColor Green
Write-Host "Run the app with:" -ForegroundColor Green
Write-Host ".\build\bin\LabyrinthVisualizer.exe" -ForegroundColor White
