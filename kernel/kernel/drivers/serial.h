#ifndef NOVA_SERIAL_H
#define NOVA_SERIAL_H

#include <stdint.h>

#define NOVA_COM1_PORT 0x3F8

void serial_init(void);
void serial_putc(char c);
void serial_write(const char *s);

#endif
