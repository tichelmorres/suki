#include <stdint.h>
#include "../suki.h"

#define WIDTH  960
#define HEIGHT 720

static uint32_t pixels[WIDTH * HEIGHT];

int main(void)
{
    suki_paint_background(pixels, WIDTH, HEIGHT, 0xFF000000);
    suki_paint_circle(pixels, WIDTH, HEIGHT, WIDTH/2, HEIGHT/2, 280, 0xFFC7CAD1);
    suki_paint_circle(pixels, WIDTH, HEIGHT, WIDTH/2, HEIGHT/2, 260, 0xFF767671);
    suki_paint_circle(pixels, WIDTH, HEIGHT, WIDTH/2, HEIGHT/2, 240, 0xFF000000);
    suki_paint_circle(pixels, WIDTH, HEIGHT, WIDTH/2, HEIGHT/2, 180, 0xFF060348);
    suki_paint_circle(pixels, WIDTH, HEIGHT, WIDTH/2, HEIGHT/2, 120, 0xFF0F08C5);
    suki_paint_circle(pixels, WIDTH, HEIGHT, WIDTH/2, HEIGHT/2,  36, 0xFF46F8F4);

    suki_write_to_ppm(pixels, WIDTH, HEIGHT, "hal9000.ppm");
    return 0;
}
