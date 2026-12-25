$ErrorActionPreference = "Stop"

$root = Split-Path -Parent $MyInvocation.MyCommand.Path

$cc = (Get-Command arm-none-eabi-gcc -ErrorAction SilentlyContinue).Source
if (-not $cc) {
    $candidates = Get-ChildItem "C:\Program Files\Arm\GNU Toolchain*\*\bin\arm-none-eabi-gcc.exe" -ErrorAction SilentlyContinue
    if ($candidates) { $cc = $candidates[0].FullName }
}
if (-not $cc) {
    throw "arm-none-eabi-gcc not found. Install GNU Arm Embedded Toolchain and add it to PATH."
}

$objcopy = Join-Path (Split-Path $cc) "arm-none-eabi-objcopy.exe"
$size = Join-Path (Split-Path $cc) "arm-none-eabi-size.exe"

New-Item -ItemType Directory -Force (Join-Path $root "build") | Out-Null
Push-Location $root
try {
    & $cc -mcpu=cortex-m3 -mthumb -Os -g -ffreestanding -fno-common -Wall -Wextra -std=c11 -Isrc src/main.c src/startup.c -nostdlib -nostartfiles "-Wl,-T,linker/stm32f103c8.ld" "-Wl,--gc-sections" "-Wl,-Map,build/firmware.map" -o build/firmware.elf
    if ($LASTEXITCODE -ne 0) { throw "compile failed" }
    & $objcopy -O binary build/firmware.elf build/firmware.bin
    & $size build/firmware.elf
} finally {
    Pop-Location
}
