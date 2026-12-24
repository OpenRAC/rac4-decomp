#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x54];
    s32 f54;
};

s32 func_00122AF8(s32, Type1 *, s8 *, void *);
s32 func_00123E28__pal(s32, Type1 *, s8 *, void *);

s32 func_00122A28__pal(Type1 *fp, s8 *fmt, void *ap) {
    s8 *p = fmt;

    while (*p) {
        if (*p == '%' && p[1]) {
            p++;
            while (*p < 'A' && p[1]) {
                p++;
            }
            switch (*p) {
            case 'E':
            case 'G':
            case 'L':
            case 'e':
            case 'f':
            case 'g':
                return func_00122AF8(fp->f54, fp, fmt, ap);
            }
        }
        p++;
    }
    return func_00123E28__pal(fp->f54, fp, fmt, ap);
}
