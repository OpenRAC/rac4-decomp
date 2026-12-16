/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004BB648 (L39); names from relocations vs retail. */
#include "common.h"


typedef struct S_004BB540 {
    s32 pad0[3];
    s32 f0C;
    s32 f10;
    s32 f14;
    s32 pad18;
    s32 f1C;
} S_004BB540;

extern s32 *func_L00_00566230(void);

extern void func_L00_004F7228(void *);

extern s32 func_L00_00506028(s32);

typedef struct S_004BB648 {
    s32 pad0[7];
    s32 f1C;
} S_004BB648;

extern s64 func_L00_00566410(s32, void *, s32, s32);
extern void func_L00_004F7210(void *);

s32 func_L00_004F7448(void *arg0, const char *arg1, s32 arg2) {
    S_004BB648 *b = arg0;
    s32 r;

    *func_L00_00566230() = 0;
    r = func_L00_00566410(b->f1C, (void *)arg1, arg2, 0);
    func_L00_004F7228(b);
    if (r <= 0 && func_L00_00506028(r) != 0) {
        func_L00_004F7210(b);
    }
    return r;
}
