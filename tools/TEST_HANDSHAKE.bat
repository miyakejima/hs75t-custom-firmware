@echo off
title HS75T Handshake Test
echo.
echo  ===================================================
echo  HS75T Handshake Test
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

%PYTHON_EXE% "%~dp0test_handshake.py"

echo.
pause

