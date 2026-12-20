#ifndef NOVA_LIMINE_H
#define NOVA_LIMINE_H

#include <stddef.h>
#include <stdint.h>

#define LIMINE_COMMON_MAGIC_0 0xc7b1dd30df4c8b3bULL
#define LIMINE_COMMON_MAGIC_1 0x2f82c616130816a1ULL

#define LIMINE_FRAMEBUFFER_REQUEST_ID_0 0x9d5827dcd881dd75ULL
#define LIMINE_FRAMEBUFFER_REQUEST_ID_1 0xa3148604f6fab11bULL

#define LIMINE_FRAMEBUFFER_REQUEST_INIT \
    { \
        .id = { \
            LIMINE_COMMON_MAGIC_0, \
            LIMINE_COMMON_MAGIC_1, \
            LIMINE_FRAMEBUFFER_REQUEST_ID_0, \
            LIMINE_FRAMEBUFFER_REQUEST_ID_1 \
        }, \
        .revision = 0, \
        .response = NULL \
    }

struct limine_framebuffer {
    uint64_t address;
    uint64_t width;
    uint64_t height;
    uint64_t pitch;
    uint16_t bpp;
    uint8_t memory_model;
    uint8_t red_mask_size;
    uint8_t red_mask_shift;
    uint8_t green_mask_size;
    uint8_t green_mask_shift;
    uint8_t blue_mask_size;
    uint8_t blue_mask_shift;
    uint8_t unused[7];
    uint64_t edid_size;
    void *edid;
};

struct limine_framebuffer_response {
    uint64_t revision;
    uint64_t framebuffer_count;
    struct limine_framebuffer **framebuffers;
};

struct limine_framebuffer_request {
    uint64_t id[4];
    uint64_t revision;
    struct limine_framebuffer_response *response;
};

#endif
