@echo off
title HS75T Bootloader Reboot Diagnostics
echo.
echo  ===================================================
echo  HS75T Bootloader Reboot Diagnostics
echo  ===================================================
echo.

:: Detect Python executable
set "PYTHON_EXE=python"
%PYTHON_EXE% --version >nul 2>&1
if errorlevel 1 (
    if exist "" (
        set "PYTHON_EXE="
    ) else (
        echo  ERROR: Python was not found in the PATH.
        echo.
        pause
        exit /b 1
    )
)

%PYTHON_EXE% "%~dp0diagnose_reboot.py"

echo.
pause

