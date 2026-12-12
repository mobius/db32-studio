$env:ZIG_GLOBAL_CACHE_DIR=Join-Path (Get-Location) 'zigcache'
foreach ($target in 'aarch64-linux-musl','riscv64-linux-musl','arm-linux-musleabihf','x86_64-linux-musl') {
    zig cc -std=c11 -target $target -O2 -ffp-contract=off -fno-fast-math -static db32.c cli.c -lm -o "db32-$target"
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    Write-Output "$target OK"
}
