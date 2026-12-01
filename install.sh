#!/usr/bin/env bash
set -e

sudo apt update

sudo apt install -y \
    build-essential \
    git \
    uuid-dev \
    nasm \
    acpica-tools \
    python3 \
    python3-pip \
    qemu-system-x86

mkdir -p "$HOME/src"
cd "$HOME/src"

if [ ! -d edk2 ]; then
    git clone https://github.com/tianocore/edk2.git
fi

cd edk2

git submodule update --init

make -C BaseTools

mkdir -p MyApp

echo "EDK II installation complete."
echo "Workspace: $HOME/src/edk2"
