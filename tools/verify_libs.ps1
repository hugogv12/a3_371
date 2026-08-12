param(
    [Parameter(Mandatory = $false)]
    [string]$ProjectRoot
)

if ([string]::IsNullOrWhiteSpace($ProjectRoot)) {
    $ProjectRoot = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)
}

$LibsDir = Join-Path ([System.IO.Path]::GetFullPath($ProjectRoot)) "libs"

$RequiredFiles = @(
    "glew\bin\x64\glew32.dll",
    "glew\include\GL\glew.h",
    "glew\lib\x64\glew32.lib",
    "glfw\include\GLFW\glfw3.h",
    "glfw\lib\x64\glfw3.dll",
    "glfw\lib\x64\glfw3dll.lib",
    "glm\glm\glm.hpp"
)

$ok = $true
foreach ($relative in $RequiredFiles) {
    $path = Join-Path $LibsDir $relative
    if (Test-Path $path) {
        Write-Host "[OK]      $relative"
    }
    else {
        Write-Host "[MISSING] $relative"
        $ok = $false
    }
}

if (-not $ok) {
    exit 1
}

Write-Host ""
Write-Host "All required third-party library files are present."
exit 0
