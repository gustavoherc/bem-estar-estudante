@echo off
rem Se o g++ nao estiver no PATH, procura nas pastas mais comuns
where g++ >nul 2>nul || set PATH=C:\w64devkit\bin;C:\raylib\w64devkit\bin;%PATH%
rem Tambem procura o WinLibs instalado pelo winget (funciona sem reiniciar o VS Code)
where g++ >nul 2>nul || for /d %%D in ("%LOCALAPPDATA%\Microsoft\WinGet\Packages\BrechtSanders.WinLibs*") do set "PATH=%%D\mingw64\bin;%PATH%"

echo 1) Compilando o back em C...
gcc -c mente.c -o mente.o
if errorlevel 1 goto erro

echo 2) Compilando o app em C++ e juntando com o back e a raylib...
g++ interface.cpp mente.o -o MenteEstudante.exe -I raylib/include -L raylib/lib -lraylib -lopengl32 -lgdi32 -lwinmm -static -mwindows
if errorlevel 1 goto erro

echo Pronto! Abrindo o app...
start "" MenteEstudante.exe
exit /b

:erro
echo Deu erro na compilacao. Veja a mensagem acima.
pause
