@echo off
cd /d "%~dp0"
echo Compiling SlotSmith GUI...
g++ -std=c++17 -O2 -municode -mwindows gui.cpp -o SlotSmith.exe -lcomdlg32
if errorlevel 1 (
 echo Build failed. Please send the error message for troubleshooting.
 pause
 exit /b 1
)
echo Build successful. Starting SlotSmith...
start "" "%~dp0SlotSmith.exe"
