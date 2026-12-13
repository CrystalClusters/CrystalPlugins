@echo off
:: Please save as GBK
setlocal enabledelayedexpansion

set "BUILD_MODE=debug"
if /I "%~1"=="release" (
    set "BUILD_MODE=release"
) else if /I "%~1"=="debug" (
    set "BUILD_MODE=debug"
) else if not "%~1"=="" (
    echo Usage: build.bat [debug^|release]
    exit /b 1
)

set "LAST_MODE="
if exist "out\.build_mode" (
    set /p LAST_MODE=<"out\.build_mode"
)
if /I not "!LAST_MODE!"=="!BUILD_MODE!" (
    if exist "out\obj" rmdir /s /q "out\obj"
    if exist "out\windows_amd64_bin" rmdir /s /q "out\windows_amd64_bin"
)

.\CCMake\windows_amd64\ccmake.exe ^
-c CCMake/build_files/windows_amd64.mc ^
-f CCMake/build_files/build.mk ^
-D build_mode=%BUILD_MODE%
set "BUILD_RESULT=%ERRORLEVEL%"
if "%BUILD_RESULT%"=="0" (
    if not exist "out" mkdir "out"
    >"out\.build_mode" echo %BUILD_MODE%
)
exit /b %BUILD_RESULT%
