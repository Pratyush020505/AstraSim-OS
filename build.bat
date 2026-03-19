@echo off
echo [AstraSim-OS] Starting Build Process...

:: Compile all .c files in src/
:: -I./include tells GCC where the headers are
:: -L./lib tells GCC where the raylib library is
:: -lraylib -lopengl32 -lgdi32 -lwinmm are the Windows graphics requirements

gcc src/*.c -o AstraSim.exe -I./include -L./lib -lraylib -lopengl32 -lgdi32 -lwinmm -lpthread

if %errorlevel% neq 0 (
    echo [ERROR] Build Failed! Check your code syntax.
    pause
    exit /b %errorlevel%
)

echo [SUCCESS] AstraSim.exe created.
echo [LAUNCH] Starting Mission Control...
AstraSim.exe
pause