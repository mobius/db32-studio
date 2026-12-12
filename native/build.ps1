$ErrorActionPreference='Stop'
Set-Location $PSScriptRoot
gcc -std=c11 -O3 -ffp-contract=off -fno-fast-math db32.c cli.c -lm -o db32.exe
if($LASTEXITCODE){exit $LASTEXITCODE}
gcc -std=c11 -O3 -ffp-contract=off -fno-fast-math db32.c player.c -municode -mwindows -lwinmm -lgdi32 -lm -o DB32-Player.exe
if($LASTEXITCODE){exit $LASTEXITCODE}
gcc -std=c11 -O3 -ffp-contract=off -fno-fast-math db32.c test_game.c -lm -o test_game.exe
if($LASTEXITCODE){exit $LASTEXITCODE}
