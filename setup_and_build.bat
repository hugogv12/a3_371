@echo off
setlocal

echo.
echo ============================================================
echo COMP 371 Assignment 3 - Setup bundled libraries and build
echo ============================================================
echo.

powershell -NoProfile -ExecutionPolicy Bypass ^
  -File "%~dp0tools\setup_libs.ps1" ^
  -ProjectRoot "%~dp0"

if errorlevel 1 (
    echo.
    echo Library setup failed.
    pause
    exit /b 1
)

where cmake >nul 2>nul
if errorlevel 1 (
    echo.
    echo Libraries are ready.
    echo CMake was not found, so open COMP371_Assignment3.sln in Visual Studio.
    pause
    exit /b 0
)

cmake -S "%~dp0" -B "%~dp0build-cmake" -G "Visual Studio 17 2022" -A x64
if errorlevel 1 (
    echo.
    echo CMake configure failed.
    pause
    exit /b 1
)

cmake --build "%~dp0build-cmake" --config Debug
if errorlevel 1 (
    echo.
    echo Build failed.
    pause
    exit /b 1
)

echo.
echo Build succeeded.
pause
