#include "gdt.h"

static struct gdt_entry gdt_entries[3] __attribute__((aligned(16)));
static struct gdt_ptr gdt_descriptor;

static void gdt_set_gate(int idx, uint32_t base, uint32_t limit,
                         uint8_t access, uint8_t granularity) {
    gdt_entries[idx].base_low = (uint16_t)(base & 0xFFFF);
    gdt_entries[idx].base_mid = (uint8_t)((base >> 16) & 0xFF);
    gdt_entries[idx].base_high = (uint8_t)((base >> 24) & 0xFF);

    gdt_entries[idx].limit_low = (uint16_t)(limit & 0xFFFF);
    gdt_entries[idx].granularity = (uint8_t)(((limit >> 16) & 0x0F) | (granularity & 0xF0));
    gdt_entries[idx].access = access;
}

static void gdt_flush(const struct gdt_ptr *ptr) {
    __asm__ volatile (
        "lgdt (%0)\n\t"
        "pushq %1\n\t"
        "leaq 1f(%%rip), %%rax\n\t"
        "pushq %%rax\n\t"
        "lretq\n\t"
        "1:\n\t"
        "movw %2, %%ds\n\t"
        "movw %2, %%es\n\t"
        "movw %2, %%fs\n\t"
        "movw %2, %%gs\n\t"
        "movw %2, %%ss\n\t"
        :
        : "r"(ptr), "i"(NOVA_GDT_KERNEL_CODE), "r"((uint16_t)NOVA_GDT_KERNEL_DATA)
        : "rax", "memory"
    );
}

void gdt_init(void) {
    /* 0x00: null descriptor */
    gdt_set_gate(0, 0, 0, 0, 0);
    /* 0x08: 64-bit kernel code (present, ring 0, code, executable, long mode) */
    gdt_set_gate(1, 0, 0xFFFFF, 0x9A, 0xA0);
    /* 0x10: 64-bit kernel data (present, ring 0, data, writable) */
    gdt_set_gate(2, 0, 0xFFFFF, 0x92, 0xC0);

    gdt_descriptor.limit = (uint16_t)(sizeof(gdt_entries) - 1);
    gdt_descriptor.base = (uint64_t)(uintptr_t)&gdt_entries[0];

    gdt_flush(&gdt_descriptor);
}
