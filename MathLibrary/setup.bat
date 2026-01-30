@echo off
REM Setup script for Windows

echo Setting up MathLibrary development environment...

REM Create virtual environment
python -m venv venv

REM Activate virtual environment
call venv\Scripts\activate.bat

REM Upgrade pip
python -m pip install --upgrade pip

REM Install development dependencies
pip install pytest numpy

echo.
echo Virtual environment created and activated!
echo.
echo To activate in the future, run:
echo   venv\Scripts\activate.bat
echo.
echo Now run: mkdir build ^&^& cd build ^&^& cmake .. ^&^& cmake --build . --config Release
