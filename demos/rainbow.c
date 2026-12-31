#include <stdint.h>
#include "../suki.h"

#define WIDTH  960
#define HEIGHT 720
#define LINES  96

static uint32_t pixels[WIDTH * HEIGHT];

static uint32_t rainbow(int hue)
{
    uint32_t up = hue % 256, down = 255 - up, r, g, b;

    switch (hue / 256) {
        case 0:  r = 255;  g = up;   b = 0;    break;
        case 1:  r = down; g = 255;  b = 0;    break;
        case 2:  r = 0;    g = 255;  b = up;   break;
        case 3:  r = 0;    g = down; b = 255;  break;
        case 4:  r = up;   g = 0;    b = 255;  break;
        default: r = 255;  g = 0;    b = down; break;
    }
    return 0xFF000000u | (b << 16) | (g << 8) | r;
}

int main(void)
{
    int right = WIDTH - 1, bottom = HEIGHT - 1;
    int perimeter = 2 * (right + bottom);

    suki_paint_background(pixels, WIDTH, HEIGHT, 0xFF000000);

    for (int i = 0; i < LINES; i++) {
        int d = i * perimeter / LINES;
        int x, y;

        if (d < right)                   { x = d;         y = 0;                    }
        else if ((d -= right) < bottom)  { x = right;     y = d;                    }
        else if ((d -= bottom) < right)  { x = right - d; y = bottom;               }
        else                             { x = 0;         y = bottom - (d - right); }

        suki_trace_line(pixels, WIDTH, HEIGHT,
                        WIDTH/2, HEIGHT/2, x, y,
                        rainbow(i * 1536 / LINES));
    }

    suki_write_to_ppm(pixels, WIDTH, HEIGHT, "rainbow.ppm");
    return 0;
}
