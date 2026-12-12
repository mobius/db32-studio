foreach($t in 'arm','arm64','riscv64') {
  $flags=@(); if ($t -eq 'arm') {$flags=@('-mfloat-abi','hard')}
  & "../tinycc/win32/$t-tcc.exe" @flags -DDB_TCC_LINUX -nostdinc -I../tinycc/include -c db32.c -o "$t.o"
  if ($LASTEXITCODE -ne 0) {exit $LASTEXITCODE}
}
