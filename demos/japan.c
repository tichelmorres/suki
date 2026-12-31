#include <stdint.h>
#include "../suki.h"

#define WIDTH  960
#define HEIGHT 720

static uint32_t pixels[WIDTH * HEIGHT];

int main(void)
{
    suki_paint_background(pixels, WIDTH, HEIGHT, 0xFFFFFFFF);
    suki_paint_circle(pixels, WIDTH, HEIGHT, WIDTH/2, HEIGHT/2, WIDTH/6, 0xFF0000FF);

    suki_write_to_ppm(pixels, WIDTH, HEIGHT, "japan.ppm");
    return 0;
}
