@echo off
echo Building Metro Route Planner...
echo.

if not exist bin mkdir bin

g++ -std=c++17 -I./include src/main.cpp src/MetroGraph.cpp src/DataLoader.cpp -o bin/MetroPlanner.exe

if %ERRORLEVEL% EQU 0 (
    echo Build successful! Executable is located at bin\MetroPlanner.exe
    echo You can run it by typing: bin\MetroPlanner.exe
) else (
    echo.
    echo Build failed. Please check the compilation errors above.
    echo Ensure you have a C++ compiler installed and in your PATH.
)
