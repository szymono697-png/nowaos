#include <stddef.h>
#include <stdint.h>
#include "limine.h"
#include "gdt.h"
#include "../drivers/serial.h"

static volatile struct limine_framebuffer_request fb_request = LIMINE_FRAMEBUFFER_REQUEST_INIT;

static void fill_rect(struct limine_framebuffer *fb, uint64_t x, uint64_t y,
                      uint64_t w, uint64_t h, uint32_t color) {
    uint8_t *base = (uint8_t *)(uintptr_t)fb->address;
    for (uint64_t py = y; py < y + h && py < fb->height; py++) {
        uint32_t *row = (uint32_t *)(base + py * fb->pitch);
        for (uint64_t px = x; px < x + w && px < fb->width; px++) {
            row[px] = color;
        }
    }
}

void nova_entry(void) {
    serial_init();
    serial_write("NOVA OS: start kernela\n");

    gdt_init();
    serial_write("NOVA OS: GDT zaladowane\n");

    if (fb_request.response != NULL && fb_request.response->framebuffer_count > 0) {
        struct limine_framebuffer *fb = fb_request.response->framebuffers[0];
        fill_rect(fb, 0, 0, fb->width, fb->height, 0x00141820);

        uint64_t bar_h = fb->height > 48 ? 48 : fb->height;
        fill_rect(fb, 0, fb->height - bar_h, fb->width, bar_h, 0x00222938);
        serial_write("NOVA OS: framebuffer gotowy\n");
    } else {
        serial_write("NOVA OS: brak framebuffera\n");
    }

    for (;;) {
        __asm__ volatile ("hlt");
    }
}
