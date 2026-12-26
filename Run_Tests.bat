@echo off
cd /d "%~dp0"
powershell.exe -NoLogo -NoProfile -ExecutionPolicy Bypass -File "%~dp0run_tests.ps1"
set "TEST_EXIT=%ERRORLEVEL%"
if not "%TEST_EXIT%"=="0" echo Test run failed with exit code %TEST_EXIT%.
echo.
pause
exit /b %TEST_EXIT%
