#include "common.h"
#include "names/pal/core.h"

typedef struct FileStream FileStream;
struct FileStream {
    char _p0[0x54];
    s32 reent;
};

s32 libc_vfprintf_r(s32, FileStream *, s8 *, void *);
s32 libc_vfiprintf_r(s32, FileStream *, s8 *, void *);

/* Formats to a stream: scans the format for floating-point conversions and uses the
   float-capable formatter `libc_vfprintf_r` if one is found, otherwise `libc_vfiprintf_r`. */
s32 libc_vfprintf(FileStream *file, s8 *fmt, void *ap) {
    s8 *cursor = fmt;

    while (*cursor) {
        if (*cursor == '%' && cursor[1]) {
            cursor++;
            while (*cursor < 'A' && cursor[1]) {
                cursor++;
            }
            switch (*cursor) {
            case 'E':
            case 'G':
            case 'L':
            case 'e':
            case 'f':
            case 'g':
                return libc_vfprintf_r(file->reent, file, fmt, ap);
            }
        }
        cursor++;
    }
    return libc_vfiprintf_r(file->reent, file, fmt, ap);
}
