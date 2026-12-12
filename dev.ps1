# Windows x86-64. Run from any directory.
param([ValidateSet('setup','build','test','all','cross','package')][string]$Task='all')
$ErrorActionPreference='Stop'
Set-StrictMode -Version Latest
function Invoke-Tool {
    $exe=$args[0]
    $params=@($args | Select-Object -Skip 1)
    & $exe @params
    if($LASTEXITCODE -ne 0){throw "$exe failed ($LASTEXITCODE) $params"}
}
function Get-VerifiedFile($Url,$File,$Hash){
    if(!(Test-Path -LiteralPath $File)){
        Invoke-Tool curl.exe -fSL --retry 2 --output "$File.part" $Url
        if((Get-FileHash "$File.part").Hash -ne $Hash){throw "Checksum mismatch for $Url"}
        Move-Item -LiteralPath "$File.part" -Destination $File
    }
    if((Get-FileHash $File).Hash -ne $Hash){throw "Checksum mismatch for $File"}
}
function Restore-Tools {
    $lock=Get-Content -Raw dependencies.json | ConvertFrom-Json
    foreach($item in $lock.repos.PSObject.Properties){
        $dir=$item.Name
        $rev=$item.Value.commit
        if(!(Test-Path $dir)){
            Invoke-Tool git clone --no-checkout --depth 1 $item.Value.url $dir
            Invoke-Tool git -C $dir fetch --depth 1 origin $rev
            Invoke-Tool git -C $dir checkout --detach $rev
        }
        if(!(Test-Path "$dir/.git") -or (git -C $dir rev-parse HEAD) -ne $rev){
            throw "Expected $dir at $rev. Move the existing directory aside before retrying."
        }
        if(git -C $dir status --porcelain --untracked-files=no){throw "Local edits in $dir. Preserve them before setup."}
    }
    $w=$lock.wgpu
    Get-VerifiedFile $w.url wgpu.zip $w.sha256
    Expand-Archive -LiteralPath wgpu.zip -DestinationPath wgpu -Force
    foreach($entry in $w.licenses.PSObject.Properties){
        $name=$entry.Name
        Get-VerifiedFile "https://raw.githubusercontent.com/gfx-rs/wgpu-native/v29.0.1.1/$name" "wgpu/$name" $entry.Value
    }
    Copy-Item wgpu/lib/wgpu_native.dll . -Force
    Invoke-Tool py -3 CUI/tools/amalgamate.py studio/vendor
    Push-Location tinycc/win32
    try { Invoke-Tool .\build-tcc.bat -c 'gcc -O1' -t x86_64 }
    finally { Pop-Location }
    if(!(Test-Path tinycc/win32/tcc.exe)){throw 'TinyCC not built'}
}
function Build-Workspace {
    Invoke-Tool powershell.exe -NoProfile -ExecutionPolicy Bypass -File native/build.ps1
    Invoke-Tool powershell.exe -NoProfile -ExecutionPolicy Bypass -File studio/build.ps1
    Invoke-Tool node kit/scripts/compress.mjs demo.asm -o demo.db32 --load 0x2d000
    foreach($demo in 'flux','starter','lumen','basalt','coast','afterglow','orbit','prism','ark','infinity'){
        Write-Host "Building $demo"
        Invoke-Tool node studio/work.mjs build $demo
    }
}
function Test-Workspace {
    Invoke-Tool node minic/test.mjs
    Invoke-Tool node minic/build.mjs --test
    Invoke-Tool node minic/smoke.mjs
    Invoke-Tool node studio/test.mjs
    Invoke-Tool node studio/work.mjs verify flux
    Invoke-Tool .\native\test_game.exe
    Invoke-Tool node native/check.mjs db32.exe
}
function Build-Cross {
    Push-Location tinycc
    try {
        Invoke-Tool gcc -O1 -s -static -DTCC_TARGET_ARM -DTCC_ARM_EABI -DTCC_ARM_VFP -DTCC_ARM_HARDFLOAT -o win32/arm-tcc.exe tcc.c
        Invoke-Tool gcc -O1 -s -static -DTCC_TARGET_ARM64 -o win32/arm64-tcc.exe tcc.c
        Invoke-Tool gcc -O1 -s -static -DTCC_TARGET_RISCV64 -o win32/riscv64-tcc.exe tcc.c
    } finally { Pop-Location }
    Push-Location native
    try {
        foreach($script in 'tiny-cross','tiny-link','cross'){
            Invoke-Tool powershell.exe -NoProfile -ExecutionPolicy Bypass -File "$script.ps1"
        }
    } finally { Pop-Location }
}
Push-Location $PSScriptRoot
try {
    if([int](node -p "process.versions.node.split('.')[0]") -lt 22){throw 'Node.js 22+ required'}
    if($Task -in 'setup','all'){Restore-Tools}
    if($Task -in 'build','all'){Build-Workspace}
    if($Task -in 'test','all'){Test-Workspace}
    if($Task -eq 'cross'){Build-Cross}
    if($Task -eq 'package'){Invoke-Tool node studio/package.mjs}
} finally { Pop-Location }
