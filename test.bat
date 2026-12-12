@echo off
:: Please save as GBK
setlocal

set "TEST_EXE=out\windows_amd64_bin\CrystalPluginsTest.exe"
if not exist "%TEST_EXE%" (
    echo Test executable not found. Run build.bat first.
    exit /b 1
)

pushd "out\windows_amd64_bin"
CrystalPluginsTest.exe %*
set "TEST_RESULT=%ERRORLEVEL%"
popd
exit /b %TEST_RESULT%
