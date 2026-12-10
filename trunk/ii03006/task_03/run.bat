@echo off
setlocal
cd /d "%~dp0"

echo Configuring and building Task 03...
cmake -S src -B build -G "MinGW Makefiles"
if errorlevel 1 exit /b 1
cmake --build build --target Task03
if errorlevel 1 exit /b 1

echo Starting the application...
build\Task03.exe
if errorlevel 1 exit /b 1

echo Generating the simulation graph...
where python >nul 2>nul
if errorlevel 1 (
    echo ERROR: Python is not installed or not available in PATH.
    exit /b 1
)
python src\plot.py build\results.png build\results.csv
if errorlevel 1 exit /b 1

echo Opening build\results.png...
start "" "%CD%\build\results.png"
endlocal
