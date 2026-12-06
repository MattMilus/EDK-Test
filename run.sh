#!/usr/bin/env bash
set -e

EDK2="$HOME/src/edk2"
APP="$EDK2/MyApp"
SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
SRC_DIR="$SCRIPT_DIR/src"

if [ ! -d "$SRC_DIR" ]; then
    echo "Source directory not found: $SRC_DIR" >&2
    exit 1
fi

cp -a "$SRC_DIR/." "$APP/"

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
wait "$PID" 2>/dev/null || true

rm -rf "$BOOT"
