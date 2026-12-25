#include "common.h"

typedef struct FileStream FileStream;
struct FileStream {
    char _p0[0x54];
    s32 reent;
};

s32 func_00122AF8(s32, FileStream *, s8 *, void *);
s32 func_00123E28__pal(s32, FileStream *, s8 *, void *);

/* Formats to a stream: scans the format for floating-point conversions and uses the
   float-capable formatter func_00122AF8 if one is found, otherwise func_00123E28__pal. */
s32 func_00122A28__pal(FileStream *file, s8 *fmt, void *ap) {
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
                return func_00122AF8(file->reent, file, fmt, ap);
            }
        }
        cursor++;
    }
    return func_00123E28__pal(file->reent, file, fmt, ap);
}
