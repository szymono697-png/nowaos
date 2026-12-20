#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD_DIR="$ROOT_DIR/build"
ISO_DIR="$ROOT_DIR/iso"
OUT_ISO="$ROOT_DIR/NOVA_OS.iso"

rm -rf "$ISO_DIR"
mkdir -p "$BUILD_DIR/obj" "$ISO_DIR/boot/limine"

clang --target=x86_64-elf -ffreestanding -fno-stack-protector -fno-pic \
  -mno-red-zone -m64 -Wall -Wextra -c "$ROOT_DIR/kernel/main.c" \
  -o "$BUILD_DIR/obj/main.o"

ld.lld -nostdlib -z max-page-size=0x1000 \
  -T "$ROOT_DIR/kernel/linker.ld" "$BUILD_DIR/obj/main.o" \
  -o "$ISO_DIR/boot/nova_kernel.elf"

cp "$ROOT_DIR/boot/limine.conf" "$ISO_DIR/boot/limine/limine.conf"
cp "$BUILD_DIR/limine/limine-bios.sys" \
   "$BUILD_DIR/limine/limine-bios-cd.bin" \
   "$BUILD_DIR/limine/limine-uefi-cd.bin" \
   "$ISO_DIR/boot/limine/"

xorriso -as mkisofs -b boot/limine/limine-bios-cd.bin \
  -no-emul-boot -boot-load-size 4 -boot-info-table \
  --efi-boot boot/limine/limine-uefi-cd.bin \
  -efi-boot-part --efi-boot-image --protective-msdos-label \
  "$ISO_DIR" -o "$OUT_ISO"

limine bios-install "$OUT_ISO"
echo "Gotowe: $OUT_ISO"
