#include "framebuffer.h"
#include <stdint.h>

int main(void) {
    fb_init(1920, 1080, 32);

    int bar_width = 1920 / 8;
    uint32_t colors[8] = {
        0xFFFFFFFF, // bianco
        0xFFFFFF00, // giallo
        0xFF00FFFF, // ciano
        0xFF00FF00, // verde
        0xFFFF0000, // rosso
        0xFF0000FF, // blu
        0xFF000000, // nero
        0xFF808080  // grigio
    };

    for (int y=0; y<1080; y++) {
        for (int x=0; x<1920; x++) {
            int idx = x / bar_width;
            fb_putpixel(x, y, colors[idx]);
        }
    }

    while(1);
    return 0;
}
