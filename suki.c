// ./build/nob
// ls | grep ppm | sed 's/.ppm//' | xargs -Ixx convert xx.ppm xx.png

#define LOGHAN_IMPLEMENTATION
#define LOGHAN_STRIP_PREFIX
#include "third_party/loghan.h"

#include "suki.h"

#define WIDTH  800
#define HEIGHT 600

static uint32_t pixels[WIDTH * HEIGHT];

int main(void) {
   // nothing for now.
   return 0;
}
