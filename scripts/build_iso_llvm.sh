clang --target=x86_64-elf -ffreestanding -fno-stack-protector -fno-pic \
  -mno-red-zone -m64 -Wall -Wextra -I "$ROOT_DIR/include" -I "$ROOT_DIR/kernel" \
  -c "$ROOT_DIR/kernel/gdt.c" -o "$BUILD_DIR/obj/gdt.o"

clang --target=x86_64-elf -ffreestanding -fno-stack-protector -fno-pic \
  -mno-red-zone -m64 -Wall -Wextra -I "$ROOT_DIR/include" -I "$ROOT_DIR/kernel" \
  -c "$ROOT_DIR/kernel/main.c" -o "$BUILD_DIR/obj/main.o"

clang --target=x86_64-elf -ffreestanding -fno-stack-protector -fno-pic \
  -mno-red-zone -m64 -Wall -Wextra -I "$ROOT_DIR/include" \
  -c "$ROOT_DIR/drivers/serial.c" -o "$BUILD_DIR/obj/serial.o"

ld.lld -nostdlib -z max-page-size=0x1000 \
  -T "$ROOT_DIR/kernel/linker.ld" \
  "$BUILD_DIR/obj/main.o" "$BUILD_DIR/obj/gdt.o" "$BUILD_DIR/obj/serial.o" \
  -o "$ISO_DIR/boot/nova_kernel.elf"
