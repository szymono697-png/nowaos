clang --target=x86_64-elf -ffreestanding -fno-stack-protector -fno-pic \
  -mno-red-zone -m64 -Wall -Wextra -I "$ROOT_DIR/include" \
  -c "$ROOT_DIR/kernel/main.c" -o "$BUILD_DIR/obj/main.o"
