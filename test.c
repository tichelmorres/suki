// NOTE: test.c does not create TEST_DIR path by itself.
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <errno.h>

#define LOGHAN_IMPLEMENTATION
#define LOGHAN_STRIP_PREFIX
#define LOGHAN_NO_COLOR
#include "thirdparty/loghan.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "thirdparty/stb_image_write.h"

#define STB_IMAGE_IMPLEMENTATION
#include "thirdparty/stb_image.h"

#include "suki.h"

#define WIDTH  128
#define HEIGHT 128

#define BACKGROUND_COLOR 0xFF262606
#define RED_COLOR        0xFF0000FF
#define GREEN_COLOR      0xFF40B344
#define BLUE_COLOR       0xFFFF0000
#define ERROR_COLOR      0xFFFF00FF

#define TEST_DIR "./test"

static uint32_t rendered_pixels[WIDTH*HEIGHT];

bool record_test_case(const char *reference_path)
{
   if (!stbi_write_png(reference_path, WIDTH, HEIGHT, 4, rendered_pixels, sizeof(uint32_t)*WIDTH)) {
      LOG(ERROR, "ERROR: could not save reference image %s: %s", reference_path, strerror(errno));
      return(false);
   }
   LOG(INFO, "RECORDED %s", reference_path);
   return(true);
}

typedef enum {
   REPLAY_PASSED,
   REPLAY_FAILED,
   REPLAY_ERRORED_COLOR,
} Replay_Result;

Replay_Result replay_test_case(const char *program_path, const char *reference_path, const char *rendered_path, const char *diff_path)
{
   Replay_Result res = REPLAY_PASSED;
   uint32_t *reference_pixels = NULL;
   uint32_t *diff_pixels = NULL;

   {
      int reference_width, reference_height;
      reference_pixels = (uint32_t*) stbi_load(reference_path, &reference_width, &reference_height, NULL, 4);
      if (reference_pixels == NULL) {
         LOG(ERROR, "ERROR: could not load reference image %s: %s", reference_path, strerror(errno));
         if (errno == ENOENT) {
            LOG(WARNING, "  To create the reference images, run: %s record", program_path);
         }
         SUKI_DEFER(REPLAY_ERRORED_COLOR);
      }

      bool same_size = reference_width == WIDTH && reference_height == HEIGHT;

      // Per-pixel work should be fine, but I'm guessing `memcmp' is faster.
      if (same_size && memcmp(reference_pixels, rendered_pixels, sizeof(rendered_pixels)) == 0) {
         LOG(INFO, "PASS %s", reference_path);
         SUKI_DEFER(REPLAY_PASSED);
      }
      /*
         PAST THIS POINT THE TEST HAS FAILED!!!
      */
      if (same_size) {
         LOG(ERROR, "FAIL %s: rendered pixels differ from the reference", reference_path);
      } else {
         LOG(ERROR, "FAIL %s: size differs (reference: %dx%d | rendered: %dx%d)",
         reference_path, reference_width, reference_height, WIDTH, HEIGHT);
      }

      if (!stbi_write_png(rendered_path, WIDTH, HEIGHT, 4, rendered_pixels, sizeof(uint32_t)*WIDTH)) {
         LOG(ERROR, "ERROR: could not save rendered image %s: %s", rendered_path, strerror(errno));
         SUKI_DEFER(REPLAY_ERRORED_COLOR);
      }

      // Anything outside either one of the images is marked as an error.
      int diff_width  = SUKI_AT_MOST(reference_width,  WIDTH);
      int diff_height = SUKI_AT_MOST(reference_height, HEIGHT);

      diff_pixels = malloc(sizeof(uint32_t)*diff_width*diff_height);
      if (diff_pixels == NULL) {
         LOG(ERROR, "ERROR: not enough memory to build diff image %s", diff_path);
         SUKI_DEFER(REPLAY_ERRORED_COLOR);
      }

      for (int y = 0; y < diff_height; ++y) {
         uint32_t *diff_row = diff_pixels + (size_t)(y*diff_width);

         const uint32_t *reference_row = y < reference_height ? reference_pixels + y*reference_width : NULL;
         const uint32_t *rendered_row  = y < HEIGHT           ? rendered_pixels  + y*WIDTH           : NULL;

         for (int x = 0; x < diff_width; ++x) {
            bool in_both = (x < reference_width  && x < WIDTH) &&
                           (y < reference_height && y < HEIGHT);

            if (in_both && reference_row[x] == rendered_row[x]) {
               diff_row[x] = rendered_row[x];
            } else {
               diff_row[x] = ERROR_COLOR;
            }
         }
      }

      if (!stbi_write_png(diff_path, diff_width, diff_height, 4, diff_pixels, sizeof(uint32_t)*diff_width)) {
         LOG(ERROR, "ERROR: could not save diff image %s: %s", diff_path, strerror(errno));
         SUKI_DEFER(REPLAY_ERRORED_COLOR);
      }

      LOG(ERROR, "  Rendered image: %s", rendered_path);
      LOG(ERROR, "  Diff image:     %s", diff_path);
      SUKI_DEFER(REPLAY_FAILED);
   }

defer:
   if (reference_pixels) stbi_image_free(reference_pixels);
   free(diff_pixels);
   return res;
}

typedef struct {
   void (*render)(void);
   const char *reference_path;
   const char *rendered_path;
   const char *diff_path;
} Test_Case;

#define DEFINE_TEST_CASE(name)                              \
{                                                           \
   .render = name,                                          \
   .reference_path = TEST_DIR "/" #name "_reference.png",   \
   .rendered_path  = TEST_DIR "/" #name "_rendered.png",    \
   .diff_path      = TEST_DIR "/" #name "_diff.png",        \
}

void test_fill_rect(void)
{
   suki_paint_background(rendered_pixels, WIDTH, HEIGHT, BACKGROUND_COLOR);

   suki_paint_rectangle(rendered_pixels, WIDTH, HEIGHT, WIDTH/4, HEIGHT/4, WIDTH/2 - WIDTH/8, HEIGHT/2 - HEIGHT/8, RED_COLOR);
   suki_paint_rectangle(rendered_pixels, WIDTH, HEIGHT, WIDTH/2, HEIGHT/2, WIDTH/2, HEIGHT/2, GREEN_COLOR);
   suki_paint_rectangle(rendered_pixels, WIDTH, HEIGHT, WIDTH/4, HEIGHT/4, 0, 0, BLUE_COLOR);
}

void test_fill_circle(void)
{
   suki_paint_background(rendered_pixels, WIDTH, HEIGHT, BACKGROUND_COLOR);

   suki_paint_circle(rendered_pixels, WIDTH, HEIGHT, 0, 0, WIDTH/2, RED_COLOR);
   suki_paint_circle(rendered_pixels, WIDTH, HEIGHT, WIDTH/2, HEIGHT/2, WIDTH/4, BLUE_COLOR);
   suki_paint_circle(rendered_pixels, WIDTH, HEIGHT, WIDTH*3/4, HEIGHT*3/4, WIDTH/4, GREEN_COLOR);
}

void test_draw_line(void)
{
   suki_paint_background(rendered_pixels, WIDTH, HEIGHT, BACKGROUND_COLOR);

   suki_trace_line(rendered_pixels, WIDTH, HEIGHT, 0, 0, WIDTH-1, HEIGHT-1, RED_COLOR);
   suki_trace_line(rendered_pixels, WIDTH, HEIGHT, WIDTH-1, 0, 0, HEIGHT-1, BLUE_COLOR);
   suki_trace_line(rendered_pixels, WIDTH, HEIGHT, WIDTH/2, 0, WIDTH/2, HEIGHT-1, GREEN_COLOR);
}

Test_Case test_cases[] = {
   DEFINE_TEST_CASE(test_fill_rect),
   DEFINE_TEST_CASE(test_fill_circle),
   DEFINE_TEST_CASE(test_draw_line),
};
#define TEST_CASES_COUNT (sizeof(test_cases)/sizeof(test_cases[0]))

int main(int argc, char **argv)
{
   assert(argc >= 1);
   const char *program_path = argv[0];
   bool record = argc >= 2 && strcmp(argv[1], "record") == 0;

   for (size_t i = 0; i < TEST_CASES_COUNT; ++i) {
      test_cases[i].render();
      if (record) {
         if (!record_test_case(test_cases[i].reference_path)) return 1;
      } else {
         if (replay_test_case(program_path, test_cases[i].reference_path, test_cases[i].rendered_path, test_cases[i].diff_path) == REPLAY_ERRORED_COLOR) return 1;
      }
   }
   return 0;
}
