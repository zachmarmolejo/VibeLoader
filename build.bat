@echo off
REM Build script for Windows (Visual Studio)

echo ============================================
echo Building OPSEC Shellcode Loader
echo ============================================
echo.

REM Check for Visual Studio
where cl.exe >nul 2>&1
if %ERRORLEVEL% NEQ 0 (
    echo [ERROR] Visual Studio compiler not found!
    echo Please run from "x64 Native Tools Command Prompt"
    exit /b 1
)

REM Create build directory
if not exist "build" mkdir build
cd build

echo [*] Compiling...
cl.exe /nologo /W4 /O2 /Zi ^
    /I..\include ^
    ..\src\main.c ^
    ..\src\file_operations.c ^
    ..\src\execution_methods.c ^
    ..\src\utils.c ^
    /link /OUT:loader.exe ntdll.lib winhttp.lib cabinet.lib

if %ERRORLEVEL% NEQ 0 (
    echo [ERROR] Compilation failed!
    cd ..
    exit /b 1
)

echo.
echo [SUCCESS] Build complete: build\loader.exe
echo.

cd ..
exit /b 0