@echo off
title HS75T Bootloader Connection Status
echo.
echo  Checking connection status for HS75T Bootloader...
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
        echo  Please run this batch file normally (double-click without Admin),
        echo  or install Python from https://python.org.
        echo.
        pause
        exit /b 1
    )
)

:: Run connection check using python
%PYTHON_EXE% -c "import hid; devs = hid.enumerate(0x0C45, 0x7040); print('  STATUS: [CONNECTED]\n  Keyboard is successfully running in ROM Bootloader (ISP) mode.\n  Hardware ID: VID:0x0C45 PID:0x7040' if devs else '  STATUS: [NOT DETECTED]\n  Keyboard is not in bootloader mode (or not connected via USB).')"

echo.
pause

