@echo off
echo Compiling Gym Management System...
g++ main.cpp core/*.cpp models/*.cpp services/*.cpp managers/*.cpp -I core -I models -I services -I managers -o gym_app.exe
if %ERRORLEVEL% equ 0 (
    echo Compilation Successful! Run gym_app.exe
) else (
    echo Compilation Failed!
)
pause
