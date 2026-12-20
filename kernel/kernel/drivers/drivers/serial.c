#include "serial.h"

static inline void outb(uint16_t port, uint8_t val) {
    __asm__ volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
}

static inline uint8_t inb(uint16_t port) {
    uint8_t ret;
    __asm__ volatile ("inb %1, %0" : "=a"(ret) : "Nd"(port));
    return ret;
}

static int serial_is_transmit_empty(void) {
    return (inb(NOVA_COM1_PORT + 5) & 0x20) != 0;
}

void serial_init(void) {
    outb(NOVA_COM1_PORT + 1, 0x00);
    outb(NOVA_COM1_PORT + 3, 0x80);
    outb(NOVA_COM1_PORT + 0, 0x03);
    outb(NOVA_COM1_PORT + 1, 0x00);
    outb(NOVA_COM1_PORT + 3, 0x03);
    outb(NOVA_COM1_PORT + 2, 0xC7);
    outb(NOVA_COM1_PORT + 4, 0x0B);
}

void serial_putc(char c) {
    if (c == '\n') {
        serial_putc('\r');
    }
    while (!serial_is_transmit_empty()) {}
    outb(NOVA_COM1_PORT, (uint8_t)c);
}

void serial_write(const char *s) {
    if (!s) {
        return;
    }
    while (*s) {
        serial_putc(*s++);
    }
}
