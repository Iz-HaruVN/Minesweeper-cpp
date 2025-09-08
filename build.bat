@echo off
echo Building Minesweeper...
echo.

REM Check if g++ is available
where g++ >nul 2>nul
if %errorlevel% neq 0 (
    echo Error: g++ compiler not found!
    echo Please install MinGW-w64 or add it to your PATH.
    echo You can download it from: https://www.mingw-w64.org/
    pause
    exit /b 1
)

REM Create output directory if it doesn't exist
if not exist "bin" mkdir bin

REM Change to minesweeper directory and compile
cd minesweeper
echo Compiling code.cpp...
g++ -std=c++17 -o ..\bin\minesweeper.exe code.cpp -static-libgcc -static-libstdc++

REM Check if compilation was successful
if %errorlevel% equ 0 (
    echo.
    echo ✓ Build successful! 
    echo Executable created: bin\minesweeper.exe
    echo.
    
    REM Copy setting file to bin directory
    if exist setting.txt (
        copy setting.txt ..\bin\setting.txt >nul
        echo Setting file copied to bin directory.
    )
    
    echo.
    echo To run the game:
    echo   cd bin
    echo   minesweeper.exe
    echo.
    pause
) else (
    echo.
    echo ✗ Build failed!
    echo Please check the error messages above.
    echo.
    pause
)

cd ..
