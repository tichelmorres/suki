/* loghan.h - v1.5.6 - tiny log handler

   USAGE:

      Do this:
         #define LOGHAN_IMPLEMENTATION
      before you include this file in *one* source file to create the implementation.

      // i.e. it should look like this:
      #include ...
      #include ...
      #include ...
      #define LOGHAN_IMPLEMENTATION
      #include "loghan.h"

      Everywhere else, just #include "loghan.h". Then you may use the main log function.

         loghan_log(LOGHAN_INFO, "listening on port %d", port);
         loghan_log(LOGHAN_ERROR, "%s", strerror(errno));

      The format passed to loghan_log() must be a string literal.
      Never pass external data as the format, unless you're ok with format string attacks.
      (Trust me, you're probably not.)

         loghan_log(LOGHAN_INFO, name);        // don't do this
         loghan_log(LOGHAN_INFO, "%s", name);  // do this instead

   OPTIONS:

      #define LOGHAN_STATIC        make all functions static (define it
                                   together with LOGHAN_IMPLEMENTATION)
      #define LOGHANDEF            override the function linkage
      #define LOGHAN_STRIP_PREFIX  expose LOG, INFO, WARNING, ERROR and NOLOGS
      #define LOGHAN_NO_COLOR      print level prefixes without ANSI color
                                   codes

   LICENSE:

      See end of file for license information.

*/

#ifndef LOGHAN_INCLUDE_LOGHAN_H
#define LOGHAN_INCLUDE_LOGHAN_H

#include <stdarg.h>
#include <stdio.h>

#ifndef LOGHANDEF
#ifdef LOGHAN_STATIC
#define LOGHANDEF static
#else
#define LOGHANDEF extern
#endif
#endif

// Lets the compiler check format strings against their arguments.
#if defined(__MINGW32__) && !defined(__clang__)
#define LOGHAN_PRINTF(f, a) __attribute__((format(__MINGW_PRINTF_FORMAT, f, a)))
#elif defined(__GNUC__) || defined(__clang__)
#define LOGHAN_PRINTF(f, a) __attribute__((format(printf, f, a)))
#else
#define LOGHAN_PRINTF(f, a)
#endif

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    LOGHAN_INFO,
    LOGHAN_WARNING,
    LOGHAN_ERROR,
    LOGHAN_NOLOGS
} loghan_level;

LOGHANDEF void loghan_vlog(loghan_level level, const char *fmt, va_list args) LOGHAN_PRINTF(2, 0);
LOGHANDEF void loghan_logf(loghan_level level, const char *fmt, ...) LOGHAN_PRINTF(2, 3);

#ifdef __cplusplus
}
#endif

#define loghan_log(level, ...) loghan_logf((level), "" __VA_ARGS__)

#ifdef LOGHAN_STRIP_PREFIX
#define LOG     loghan_log
#define INFO    LOGHAN_INFO
#define WARNING LOGHAN_WARNING
#define ERROR   LOGHAN_ERROR
#define NOLOGS  LOGHAN_NOLOGS
#endif

#endif /* LOGHAN_INCLUDE_LOGHAN_H */

#ifdef LOGHAN_IMPLEMENTATION

#include <stdlib.h>

#ifdef LOGHAN_NO_COLOR
#define LOGHAN_PREFIX(color, label) label ": "
#else
#define LOGHAN_PREFIX(color, label) "\x1b[" color "m" label ":\x1b[0m "
#endif

LOGHANDEF void loghan_vlog(loghan_level level, const char *fmt, va_list args)
{
    const char *prefix;

    switch (level) {
        case LOGHAN_INFO:    prefix = LOGHAN_PREFIX("36", "INFO");    break;
        case LOGHAN_WARNING: prefix = LOGHAN_PREFIX("33", "WARNING"); break;
        case LOGHAN_ERROR:   prefix = LOGHAN_PREFIX("31", "ERROR");   break;
        case LOGHAN_NOLOGS:  return;
        default:
            fprintf(stderr, "%s:%d: UNREACHABLE: loghan_level\n", __FILE__, __LINE__);
            abort();
    }

    fputs(prefix, stderr);
    vfprintf(stderr, fmt, args);
    fputc('\n', stderr);
}

LOGHANDEF void loghan_logf(loghan_level level, const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    loghan_vlog(level, fmt, args);
    va_end(args);
}

#endif /* LOGHAN_IMPLEMENTATION */

/*
   revision history:
      1.5.6  (2026-12-19) fix bizarre double definition when implementation is included
      1.5.5  (2026-12-13) documentation fixes
      1.5.4  (2026-12-08) fix warning on MinGW GCC
      1.5.3  (2026-12-03) fix more warnings
      1.5.2  (2026-08-30) fix warning
      1.5.1  (2026-08-28) fix LOGHAN_STATIC linkage
      1.5.0  (2026-08-26) add LOGHAN_STRIP_PREFIX
      1.4.0  (2026-08-21) loghan_log() requires a string literal format;
                          documentation fixes
      1.3.1  (2026-08-18) reset terminal color after level prefix
      1.3.0  (2026-08-16) colored level prefixes
      1.2.0  (2026-08-12) add loghan_vlog();
                          abort on invalid loghan_level
      1.1.0  (2026-08-07) compile-time format checking;
                          add LOGHAN_STATIC and LOGHANDEF
      1.0.1  (2026-08-02) fix missing <stdarg.h> include
      1.0.0  (2026-07-30) first released version
*/

/*
------------------------------------------------------------------------------
This software is available under 2 licenses -- choose whichever you prefer.
------------------------------------------------------------------------------
ALTERNATIVE A - MIT License
Copyright (c) 2026 Michel Torres
Permission is hereby granted, free of charge, to any person obtaining a copy of
this software and associated documentation files (the "Software"), to deal in
the Software without restriction, including without limitation the rights to
use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies
of the Software, and to permit persons to whom the Software is furnished to do
so, subject to the following conditions:
The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.
THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
------------------------------------------------------------------------------
ALTERNATIVE B - Public Domain (www.unlicense.org)
This is free and unencumbered software released into the public domain.
Anyone is free to copy, modify, publish, use, compile, sell, or distribute this
software, either in source code form or as a compiled binary, for any purpose,
commercial or non-commercial, and by any means.
In jurisdictions that recognize copyright laws, the author or authors of this
software dedicate any and all copyright interest in the software to the public
domain. We make this dedication for the benefit of the public at large and to
the detriment of our heirs and successors. We intend this dedication to be an
overt act of relinquishment in perpetuity of all present and future rights to
this software under copyright law.
THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN
ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION
WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
------------------------------------------------------------------------------
*/
