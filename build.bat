@echo off
:: Please save as GBK
setlocal enabledelayedexpansion

.\CCMake\windows_amd64\ccmake.exe ^
-c CCMake/build_files/windows_amd64.mc ^
-f CCMake/build_files/build.mk