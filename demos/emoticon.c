#include <stdint.h>
#include "../suki.h"

#define WIDTH  960
#define HEIGHT 720

static uint32_t pixels[WIDTH * HEIGHT];

int main(void)
{
    /* '-' little face */
    int rw = (WIDTH/16)*4, rh = (HEIGHT/30)*4;

    suki_paint_background(pixels, WIDTH, HEIGHT, 0xFF808000);
    suki_paint_rectangle(pixels, WIDTH, HEIGHT, rw, rh,
                         WIDTH/2 - rw/2, HEIGHT/2 - rh/2 + HEIGHT/5, 0xFF000000);
    suki_paint_rectangle(pixels, WIDTH, HEIGHT, rh, rw,
                         WIDTH/2 - rh/2 - HEIGHT/3, HEIGHT/2 - rw/2 - WIDTH/10, 0xFF000000);
    suki_paint_rectangle(pixels, WIDTH, HEIGHT, rh, rw,
                         WIDTH/2 - rh/2 + HEIGHT/3, HEIGHT/2 - rw/2 - WIDTH/10, 0xFF000000);

    suki_write_to_ppm(pixels, WIDTH, HEIGHT, "emoticon.ppm");
    return 0;
}
