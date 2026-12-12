$env:ZIG_GLOBAL_CACHE_DIR=Join-Path (Get-Location) 'zigcache'
foreach ($item in @('arm64:aarch64-linux-musl','arm:arm-linux-musleabihf','riscv64:riscv64-linux-musl')) {
  $name,$target=$item.Split(':')
  zig cc -target $target -O2 -ffp-contract=off -static "$name.o" cli.c -lm -o "tiny-$target"
  if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
  Write-Output "$name link status $LASTEXITCODE"
}
