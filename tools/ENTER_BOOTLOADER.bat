@echo off
title HS75T Bootloader Entry
echo.
echo  HS75T Bootloader Entry Tool
echo  ============================
echo.

:: Detect Python executable
set "PYTHON_EXE=python"

:: Test default python command
%PYTHON_EXE% --version >nul 2>&1
if errorlevel 1 (
    :: Try local user Python 3.11 path directly (since user-installed Python isn't in System PATH for Administrator)
    if exist "" (
        set "PYTHON_EXE="
    ) else (
        echo  ERROR: Python was not found in the PATH.
        echo  If you ran this as Administrator, Windows does not load your User PATH.
        echo  Please run this batch file normally (double-click without Run as Administrator),
        echo  as Administrator privileges are NOT required.
        echo.
        pause
        exit /b 1
    )
)

:: Install hidapi module if missing
%PYTHON_EXE% -c "import hid" >nul 2>&1
if errorlevel 1 (
    echo  Installing 'hidapi' module...
    %PYTHON_EXE% -m pip install hidapi
    echo.
)

:: Run the reboot script
%PYTHON_EXE% "%~dp0reboot_to_bootloader.py"

