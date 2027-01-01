// Suki's Unfinished, Keep Imagining
// S      U           K    I

#ifndef SUKI_H_
#define SUKI_H_

/*
   @Performance  Lots of branching instructions could be suppressed
                   if we were sure that some parameters would never
                   be passed negative.
*/

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <errno.h>

#include <math.h> // suki_draw_circle_of_lines

#define SUKI_ABS(x) (x) > 0 ? (x) : -(x)

#define SUKI_AT_LEAST(x, y)      ((x) >= (y) ? (x) : (y))
#define SUKI_AT_MOST(x, y)       ((x) <= (y) ? (x) : (y))
#define SUKI_IN_BETWEEN(t, a, b) ((t) <  (a) ? (a) : (t) > (b) ? (b) : (t))

#define SUKI_UNUSED(val) (void)(val)
#define SUKI_DEFER(val) do { res=val; goto defer; } while(0)

// #define SUKI_UNIMPLEMENTED(msg) do {                                                                         \
//                                     fprintf(stderr, "%s:%d: UNIMPLEMENTED: %s\n", __FILE__, __LINE__, msg);  \
//                                     exit(1);                                                                 \
//                                 } while (0)
// #define SUKI_UNREACHABLE(msg)   do {                                                                         \
//                                     fprintf(stderr, "%s:%d: UNREACHABLE: %s\n",   __FILE__, __LINE__, msg);  \
//                                     exit(1);                                                                 \
//                                 } while (0)

void suki_paint_background(uint32_t* p, int pw, int ph, uint32_t clr)
{
   size_t cnt=(size_t)pw*(size_t)ph;
   for(size_t i=0; i<cnt; ++i) p[i]=clr;
}

void suki_paint_rectangle(uint32_t* p, int pw, int ph, int rw, int rh, int x0, int y0, uint32_t clr)
{
   if(pw <= 0 || ph <= 0) return;
   if(rw <= 0 || rh <= 0) return;

   x0 = SUKI_AT_LEAST(x0, 0);
   y0 = SUKI_AT_LEAST(y0, 0);

   for(int y=y0; y<rh+y0; ++y) {
      uint32_t* row = p + (size_t)y*(size_t)pw;
      for(int x=x0; x<rw+x0; ++x) {
         row[x] = clr;
      }
   }
}

void suki_paint_circle(uint32_t* p, int pw, int ph, int cx, int cy, int r, uint32_t clr)
{
   if(pw <= 0 || ph <= 0) return;

   int x0 = SUKI_AT_LEAST(cx - r, 0);
   int y0 = SUKI_AT_LEAST(cy - r, 0);

   int x1 = SUKI_AT_MOST(cx + r, pw-1);
   int y1 = SUKI_AT_MOST(cy + r, ph-1);

   int rsq=r*r;

   for(int y=y0; y<=y1; ++y) {
      int dy=y-cy;
      int dysq=dy*dy;

      uint32_t* row = p + (size_t)y*(size_t)pw;
      for(int x=x0; x<=x1; ++x) {
         int dx=x-cx;
         // https://www.matweb.cz/en/equation-of-a-circle/
         if((dx*dx) + dysq <= rsq) row[x] = clr;
      }
   }
}

// Resources:
//    https://en.wikipedia.org/wiki/Bresenham's_line_algorithm
//    https://www.vertexfragment.com/ramblings/bresenham-lines/
//    https://developerinsider.co/bresenham-line-drawing-algorithm-c-program/
// This has some modifications for the sake of performance.
void suki_trace_line(uint32_t* p, int pw, int ph, int x0, int y0, int x1, int y1, uint32_t color)
{
   if(pw <= 0 || ph <= 0) return;

   if(x0 < 0 || x1 < 0 || x0 >= pw || x1 >= pw) return;
   if(y0 < 0 || y1 < 0 || y0 >= ph || y1 >= ph) return;

   int dx = SUKI_ABS(x1 - x0), dy = SUKI_ABS(y1 - y0);

   int major_step = (x1 >= x0) ? 1  : -1;
   int minor_step = (y1 >= y0) ? pw : -pw;

   int major_len = dx, minor_len = dy;

   if(dy > dx) {   // swap major axis to y
      major_len=dy; minor_len=dx;

      int tmp = major_step;
      major_step = minor_step;
      minor_step = tmp;
   }

   int inc = 2*minor_len, dec = 2*major_len;
   int D = 0;

   size_t i = (size_t)y0 * (size_t)pw + (size_t)x0;
   for(int n=0; n<=major_len; ++n) {
      p[i] = color;
      i   += (size_t)major_step;
      D += inc;
      if(D > major_len) { i += (size_t)minor_step; D -= dec; }
   }
}

// We should implement proper lookup tables somewhere soon.
// CORDIC:
//    https://www.dcs.gla.ac.uk/~jhw/cordic/index.html
//    https://en.wikibooks.org/wiki/Trigonometry/For_Enthusiasts/The_CORDIC_Algorithm
// LUTs:
//    https://gbadev.net/tonc/fixed.html#sec-lut
//    https://gbadev.net/tonc/affine.html#sec-luts
// I heard you could use 16.16 floats encoded by powers of two
// and bitwise ops in order to access trigonometric LUTs fastly.
// Take a look at it later.
void suki_draw_circle_of_lines(uint32_t* p, int pw, int ph, int cx, int cy, int r, int lns, uint32_t clr)
{
   if(pw <= 0 || ph <= 0) return;
   
   if(r < 0 || lns <= 0)            return;
   if(cx < r || cy < r)             return;
   if(cx >= pw - r || cy >= ph - r) return;

   //                2*pi
   //            ____________
   //           v            v
   float step = 6.28318530718f / (float)lns;

   for(int i = 0; i < lns; ++i) {
      float angle = (float)i * step;

      int x = cx + (int)lroundf((float)r * cosf(angle));
      int y = cy + (int)lroundf((float)r * sinf(angle));

      suki_trace_line(p, pw, ph, cx, cy, x,  y, clr);
   }
}

// Resources:
//    https://en.wikipedia.org/wiki/Midpoint_circle_algorithm#Jesko's_method
//    https://schwarzers.com/algorithms/
// This last resource is particularly interesting.
// As it seems (I didn't research profoundly), Jesko Schwarzer himself wrote it.
void suki_trace_circle(uint32_t* p, int pw, int ph, int cx, int cy, int r, uint32_t clr)
{
   if(pw <= 0 || ph <= 0) return;
   if(r<0 || cx<r || cy<r || cx >= pw-r || cy >= ph-r) return;

   for(int x=r, y=0, t=r/16; y<=x; ) {
      size_t cypy = (size_t)(cy+y)*(size_t)pw;
      size_t cymy = (size_t)(cy-y)*(size_t)pw;
      size_t cypx = (size_t)(cy+x)*(size_t)pw;
      size_t cymx = (size_t)(cy-x)*(size_t)pw;

      size_t cxpx = (size_t)(cx+x);
      size_t cxmx = (size_t)(cx-x);
      size_t cxpy = (size_t)(cx+y);
      size_t cxmy = (size_t)(cx-y);

      p[cypy + cxpx] = clr;
      p[cypy + cxmx] = clr;
      p[cymy + cxpx] = clr;
      p[cymy + cxmx] = clr;
      p[cypx + cxpy] = clr;
      p[cypx + cxmy] = clr;
      p[cymx + cxpy] = clr;
      p[cymx + cxmy] = clr;

      ++y;
      t += y;
      if(t >= x) {
         t -= x;
         --x;
      }
   }
}

// Failed to implement Jesko's method and it resulted in a diamond renderer.
// Not complaining.

// void suki_trace_diamond(uint32_t* p, int pw, int ph, int cx, int cy, int r, uint32_t clr)
// {
//    if(pw <= 0 || ph <= 0) return;
//    if(r<0 || cx<r || cy<r || cx >= pw-r || cy >= ph-r) return;

//    for(size_t x=(size_t)r, y=0, t=(size_t)r/16; y<=x; ) {
//       size_t cypy = ((size_t)cy+y)*(size_t)pw;
//       size_t cymy = ((size_t)cy-y)*(size_t)pw;
//       size_t cypx = ((size_t)cy+x)*(size_t)pw;
//       size_t cymx = ((size_t)cy-x)*(size_t)pw;

//       size_t cxpx = (size_t)cx+x;
//       size_t cxmx = (size_t)cx-x;
//       size_t cxpy = (size_t)cx+y;
//       size_t cxmy = (size_t)cx-y;

//       p[cypy + cxpx] = clr;
//       p[cypy + cxmx] = clr;
//       p[cymy + cxpx] = clr;
//       p[cymy + cxmx] = clr;
//       p[cypx + cxpy] = clr;
//       p[cypx + cxmy] = clr;
//       p[cymx + cxpy] = clr;
//       p[cymx + cxmy] = clr;

//       ++y;
//       t += y;
//       if(t - x >= 0) {
//          t -= x;
//          --x;
//       }
//    }
// }

int suki_write_to_ppm(uint32_t* p, int pw, int ph, const char* path)
{
   int res=0;
   FILE* f = NULL;

   {
      f = fopen(path, "wb");
      if(f == NULL) SUKI_DEFER(errno);

      // PPM P6 header
      fprintf(f, "P6\n%d %d\n255\n", pw, ph);
      if(ferror(f)) SUKI_DEFER(errno);

      size_t cnt=(size_t)pw*(size_t)ph;
      for(size_t i=0; i<cnt; ++i) {
         // uint32_t is ABGR, but... little endianness  b'-'
         // Example: 0xFF0000FF is red
         const uint8_t bytes[3] = {
          //                      0x
            (p[i]    )&0xFF,   // FF  (RR)
            (p[i]>>8 )&0xFF,   // 00  (GG)
            (p[i]>>16)&0xFF    // 00  (BB)
          //(p[i]>>32)&0xFF    // FF  (AA)  PPM doesn't support alpha channels
         };
         fwrite(bytes, sizeof(bytes), 1, f);
         if(ferror(f)) SUKI_DEFER(errno);
      }
   }

defer:
   if(f) fclose(f);
   return res;
}

#endif // SUKI_H_
