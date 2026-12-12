@echo off
rem ==========================================================================
rem  configurar.bat - roda UMA VEZ depois de clonar o repositorio.
rem  Baixa a raylib 4.5.0 (so a pasta src) e compila a biblioteca estatica
rem  bibliotecas\raylib\src\libraylib.a com o MinGW (g++ / mingw32-make).
rem ==========================================================================
setlocal
cd /d "%~dp0"

echo === Configurando o projeto Mesa de Xadrez ===

where g++ >nul 2>nul
if errorlevel 1 (
    echo [ERRO] g++ nao encontrado. Instale o MinGW e coloque a pasta bin no PATH.
    exit /b 1
)
where mingw32-make >nul 2>nul
if errorlevel 1 (
    echo [ERRO] mingw32-make nao encontrado. Ele vem junto com o MinGW.
    exit /b 1
)

if exist bibliotecas\raylib\src\libraylib.a (
    echo A raylib ja esta compilada. Nada a fazer.
    exit /b 0
)

if not exist bibliotecas\raylib\src\raylib.h (
    echo Baixando raylib 4.5.0 do GitHub...
    curl -L -o bibliotecas\raylib.tar.gz https://github.com/raysan5/raylib/archive/refs/tags/4.5.0.tar.gz
    if errorlevel 1 goto erro
    tar -xzf bibliotecas\raylib.tar.gz -C bibliotecas raylib-4.5.0/src
    if errorlevel 1 goto erro
    move bibliotecas\raylib-4.5.0 bibliotecas\raylib >nul
    del bibliotecas\raylib.tar.gz
)

echo Compilando a raylib (sem os modulos de audio e modelos, que nao usamos)...
mingw32-make -C bibliotecas\raylib\src PLATFORM=PLATFORM_DESKTOP CC=gcc RAYLIB_MODULE_AUDIO=FALSE RAYLIB_MODULE_MODELS=FALSE -j4
if errorlevel 1 goto erro

echo.
echo Pronto! Agora rode executar.bat
exit /b 0

:erro
echo [ERRO] Falha na configuracao. Veja as mensagens acima.
exit /b 1
