$ErrorActionPreference='Stop'
Set-Location "$PSScriptRoot/.."
$tcc='.\tinycc\win32\tcc.exe'
function Compile-Studio {
 & $tcc @args
 if($LASTEXITCODE){throw "TinyCC failed"}
}
Compile-Studio -DCUI_NO_APP -DCUI_NO_STB_IMAGE -c studio/cui_tcc.c -o studio/cui.o
Compile-Studio -Iwgpu/include -c studio/present.c -o studio/present.o
Compile-Studio -impdef wgpu_native.dll -o studio/wgpu_native.def
Compile-Studio -DCUI_NO_APP -mwindows studio/main.c native/db32.c studio/cui.o studio/present.o studio/wgpu_native.def -lgdi32 -luser32 -o DB32-Studio.exe
Compile-Studio native/db32.c native/cli.c -o native/tcc-host.exe
if(!(Test-Path native/db32.exe)){Copy-Item native/tcc-host.exe native/db32.exe}
