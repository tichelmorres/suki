#include <stdint.h>
#include "../suki.h"

#define WIDTH  960
#define HEIGHT 720

static uint32_t pixels[WIDTH * HEIGHT];

int main(void)
{
    suki_paint_background(pixels, WIDTH, HEIGHT, 0xFF000000);
    suki_draw_circle_of_lines(pixels, WIDTH, HEIGHT,
                              WIDTH/2, HEIGHT/2, WIDTH/3, 142, 0xFFFF0000);
    suki_trace_line(pixels, WIDTH, HEIGHT, WIDTH/2, 0, WIDTH/2, HEIGHT-1, 0xFF00FF00);
    suki_trace_line(pixels, WIDTH, HEIGHT, 0, HEIGHT/2, WIDTH-1, HEIGHT/2, 0xFF0000FF);

    suki_write_to_ppm(pixels, WIDTH, HEIGHT, "star.ppm");
    return 0;
}
