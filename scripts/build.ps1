$ErrorActionPreference = "Stop"

$projectRoot = Split-Path -Parent $PSScriptRoot
$sourceRoot = Join-Path $projectRoot "src"
$raylibRoot = "C:/raylib/raylib/src"
$compiler = "C:/raylib/w64devkit/bin/g++.exe"
$outputFile = Join-Path $projectRoot "game.exe"

if (-not (Test-Path -LiteralPath $compiler)) {
    Write-Error "Compiler not found: $compiler"
    exit 1
}

if (-not (Test-Path -LiteralPath (Join-Path $raylibRoot "raylib.h"))) {
    Write-Error "raylib.h not found in $raylibRoot. Update the raylib path in scripts/build.ps1."
    exit 1
}

$sourceFiles = @(
    Get-ChildItem -LiteralPath $sourceRoot -Filter "*.cpp" -File -Recurse |
        Sort-Object FullName |
        ForEach-Object { $_.FullName }
)

if ($sourceFiles.Count -eq 0) {
    Write-Error "No .cpp files found under $sourceRoot"
    exit 1
}

$compilerArgs = @(
    "-std=c++17",
    "-g",
    "-I$raylibRoot",
    "-L$raylibRoot"
) + $sourceFiles + @(
    "-o",
    $outputFile,
    "-lraylib",
    "-lopengl32",
    "-lgdi32",
    "-lwinmm"
)

& $compiler @compilerArgs
exit $LASTEXITCODE
