param(
    [Parameter(Mandatory = $false)]
    [string]$ProjectRoot
)

$ErrorActionPreference = "Stop"

if ([string]::IsNullOrWhiteSpace($ProjectRoot)) {
    $ProjectRoot = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)
}

$ProjectRoot = [System.IO.Path]::GetFullPath($ProjectRoot)
$LibsDir = Join-Path $ProjectRoot "libs"

$RequiredFiles = @(
    "glew\bin\x64\glew32.dll",
    "glew\include\GL\glew.h",
    "glew\lib\x64\glew32.lib",
    "glfw\include\GLFW\glfw3.h",
    "glfw\lib\x64\glfw3.dll",
    "glfw\lib\x64\glfw3dll.lib",
    "glm\glm\glm.hpp"
)

function Test-LibsReady {
    foreach ($relative in $RequiredFiles) {
        if (-not (Test-Path (Join-Path $LibsDir $relative))) {
            return $false
        }
    }
    return $true
}

if (Test-LibsReady) {
    Write-Host "Third-party libraries are already present under libs/."
    exit 0
}

Write-Host ""
Write-Host "COMP 371 Assignment 3 - setting up third-party libraries"
Write-Host "Source: https://github.com/hugogv12/assignment2_371"
Write-Host ""

$TempRoot = Join-Path ([System.IO.Path]::GetTempPath()) ("comp371_a3_libs_" + [Guid]::NewGuid().ToString("N"))
$ZipPath = Join-Path $TempRoot "assignment2_371.zip"
$ExtractDir = Join-Path $TempRoot "extract"

New-Item -ItemType Directory -Force -Path $TempRoot | Out-Null
New-Item -ItemType Directory -Force -Path $ExtractDir | Out-Null
New-Item -ItemType Directory -Force -Path $LibsDir | Out-Null

try {
    $Uri = "https://github.com/hugogv12/assignment2_371/archive/refs/heads/main.zip"

    Write-Host "Downloading the public Assignment 2 repository..."
    Invoke-WebRequest -Uri $Uri -OutFile $ZipPath -UseBasicParsing

    Write-Host "Extracting..."
    Expand-Archive -LiteralPath $ZipPath -DestinationPath $ExtractDir -Force

    $SourceLibs = Join-Path $ExtractDir "assignment2_371-main\libs"
    if (-not (Test-Path $SourceLibs)) {
        throw "Could not find libs/ inside the downloaded Assignment 2 archive."
    }

    Write-Host "Copying GLFW, GLEW and GLM into this project..."
    Copy-Item -Path (Join-Path $SourceLibs "*") `
              -Destination $LibsDir `
              -Recurse `
              -Force

    if (-not (Test-LibsReady)) {
        $missing = @()
        foreach ($relative in $RequiredFiles) {
            if (-not (Test-Path (Join-Path $LibsDir $relative))) {
                $missing += $relative
            }
        }

        throw ("Library setup finished but required files are missing:`n  " +
               ($missing -join "`n  "))
    }

    Write-Host ""
    Write-Host "Library setup complete."
    Write-Host "The project is now self-contained under libs/."
    Write-Host ""
}
finally {
    if (Test-Path $TempRoot) {
        Remove-Item -LiteralPath $TempRoot -Recurse -Force -ErrorAction SilentlyContinue
    }
}
