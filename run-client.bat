@echo off
setlocal
rem Double-click launcher for InputRedirectionClient-UPD.
rem Adds the conda env's DLL directory to PATH (no full conda activation
rem needed) and starts the built executable from this script's folder.

set "DLLDIR=%USERPROFILE%\miniconda3\envs\inputredir\Library\bin"
if not exist "%DLLDIR%\Qt6Core.dll" set "DLLDIR=%USERPROFILE%\miniconda3\envs\inputredir\bin"
if not exist "%DLLDIR%\Qt6Core.dll" (
    echo [run-client] Conda env 'inputredir' not found.
    echo              Create it first:  conda env create -f environment.yml
    pause
    exit /b 1
)

set "PATH=%DLLDIR%;%PATH%"
cd /d "%~dp0"

set "EXE=build-win\InputRedirectionClient.exe"
if not exist "%EXE%" set "EXE=build\InputRedirectionClient.exe"
if not exist "%EXE%" (
    echo [run-client] No executable found - build it first, see README.
    pause
    exit /b 1
)

start "" "%EXE%"
endlocal
