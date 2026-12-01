#!/usr/bin/env bash
set -e

EDK2="$HOME/src/edk2"
APP="$EDK2/MyApp"

cp "$1" "$APP/main.c"
cp "$(dirname "$1")/main.inf" "$APP/main.inf"

cd "$EDK2"
. edksetup.sh BaseTools

build -a X64 -t GCC -p OvmfPkg/OvmfPkgX64.dsc

EFI="$EDK2/Build/OvmfX64/DEBUG_GCC/X64/main.efi"
BIOS="$EDK2/Build/OvmfX64/DEBUG_GCC/FV/OVMF.fd"

BOOT=$(mktemp -d)
mkdir -p "$BOOT/EFI/BOOT"
cp "$EFI" "$BOOT/EFI/BOOT/BOOTX64.EFI"

qemu-system-x86_64 \
    -bios "$BIOS" \
    -drive "format=raw,file=fat:rw:$BOOT,if=ide" \
    -net none &

PID=$!
sleep 7
kill "$PID" 2>/dev/null || true
wait "$PID" 2>/dev/null || true

rm -rf "$BOOT"
