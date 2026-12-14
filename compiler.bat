@echo off
rem Compiles the project with the portable Zig C compiler (folder ..\outils\zig)
cd /d "%~dp0"
"..\outils\zig\zig.exe" cc -Wall -std=c99 -o router.exe main.c packet.c stack.c queue.c router.c screen.c
if errorlevel 1 (
    echo Compilation failed.
) else (
    echo router.exe is ready.
)
pause
