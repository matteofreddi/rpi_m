#include "framebuffer.h"
#include <stdint.h>

static volatile unsigned int __attribute__((aligned(16))) mbox[36];
static uint32_t *fb = 0;
static int pitch;

#define VIDEOCORE_MBOX 0x2000B880
#define MBOX_WRITE (VIDEOCORE_MBOX+0x20)
#define MBOX_STATUS (VIDEOCORE_MBOX+0x18)
#define MBOX_RESPONSE 0x80000000
#define MBOX_FULL 0x80000000
#define MBOX_EMPTY 0x40000000

static void mbox_write(unsigned int message, unsigned int channel) {
    while (*(volatile unsigned int*)MBOX_STATUS & MBOX_FULL);
    *(volatile unsigned int*)MBOX_WRITE = (message & ~0xF) | (channel & 0xF);
}

static unsigned int mbox_read(unsigned int channel) {
    unsigned int r;
    do {
        while (*(volatile unsigned int*)MBOX_STATUS & MBOX_EMPTY);
        r = *(volatile unsigned int*)(VIDEOCORE_MBOX+0x00);
    } while ((r & 0xF) != channel);
    return r & ~0xF;
}

int fb_init(int width, int height, int depth) {
    mbox[0] = 35*4;
    mbox[1] = 0; // request
    mbox[2] = 0x48003; mbox[3] = 8; mbox[4] = 8; mbox[5] = width; mbox[6] = height; // phys size
    mbox[7] = 0x48004; mbox[8] = 8; mbox[9] = 8; mbox[10] = width; mbox[11] = height; // virt size
    mbox[12] = 0x48009; mbox[13] = 8; mbox[14] = 8; mbox[15] = 0; mbox[16] = 0; // virt offset
    mbox[17] = 0x48005; mbox[18] = 4; mbox[19] = 4; mbox[20] = depth; // depth
    mbox[21] = 0x48006; mbox[22] = 4; mbox[23] = 4; mbox[24] = 0; // pixel order
    mbox[25] = 0x40001; mbox[26] = 8; mbox[27] = 8; mbox[28] = 16; mbox[29] = 0; // FB alloc
    mbox[30] = 0x40008; mbox[31] = 4; mbox[32] = 4; mbox[33] = 0; // pitch
    mbox[34] = 0; // end tag

    mbox_write((unsigned int)((unsigned long)mbox & ~0xF) | 8, 8);
    mbox_read(8);

    fb = (uint32_t *)((unsigned long)mbox[28] & 0x3FFFFFFF);
    pitch = mbox[33] / 4;
    return 0;
}

void fb_putpixel(int x, int y, uint32_t color) {
    fb[y*pitch + x] = color;
}
