@echo off
set PATH=C:\raylib\w64devkit\bin;%PATH%
echo [BUILDING ASTRASIM-OS...]
gcc src/*.c -o AstraSim.exe -I./include -L./lib -lraylib -lopengl32 -lgdi32 -lwinmm
if %errorlevel% equ 0 (
    echo [SUCCESS] Launching...
    AstraSim.exe
) else (
    echo [ERROR] Build failed.
    pause
)