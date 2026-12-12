@echo off
rem Compila (so o que mudou) e abre o programa.
cd /d "%~dp0"
mingw32-make
if errorlevel 1 (
    echo [ERRO] A compilacao falhou. Veja as mensagens acima.
    pause
    exit /b 1
)
xadrez.exe
