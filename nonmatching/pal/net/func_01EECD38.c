/* cflags: @ee296 -Os -G0 -mno-split-addresses -Wa,-G0 */
/* PAL SCES_532.85 near miss. BYTES 56/468 (27 words differ).
 * First differing words at +0x4, +0x8, +0x38, +0x3C.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_01EECD38__pal nonmatching/pal/net/func_01EECD38.c --diff
 */
#include "common.h"

typedef struct Type1 Type1;

typedef struct {
    u8 f0[0x10];
    void (*f10)(Type1 *, void *, f32, f32, u32, char *, s32, s32, s32, const char *);
    u8 f14[0x30];
    void (*f44)(Type1 *, void *, f32, f32, f32, f32, f32, u32, u32, s32, s32, s32, const char *);
} Type2;

struct Type1 {
    Type2 *f0;
};

typedef struct {
    u64 f0;
    u32 f8;
    u8 pad[12];
} Type3;

extern u32 D_0016E42C;
extern Type3 D_0019C010[];
extern char D_0019C020[];
extern char D_0019C028[];
extern char D_0019C030[];
extern char D_0019C038[];
extern char *func_0011A5D0(char *, const char *);

void func_01EECD38__pal(Type1 *object, void *target, f32 x, f32 y, f32 width, f32 height) {
    Type3 text;
    u32 n = ++D_0016E42C, m;
    u32 lo = 15;

    text.f0 = D_0019C010[0].f0;
    text.f8 = D_0019C010[0].f8;
    if (lo < n) {
        if (n < 30) {
            func_0011A5D0((char *)&text, D_0019C020);
            goto draw;
        }
    }
    lo = 30;
    m = D_0016E42C;
    if (lo < m) {
        if (m < 45) {
            func_0011A5D0((char *)&text, D_0019C028);
            goto draw;
        }
    }
    lo = 45;
    if (lo < m) {
        if (m < 60) {
            func_0011A5D0((char *)&text, D_0019C030);
            goto draw;
        }
    }
    {
        lo = 60;
        D_0016E42C = lo < m ? 0 : m;
    }
draw:
    object->f0->f44(object, target, x, y, width, height, 1000000.0f, 0xFF000000, 0xFF0000FF, 2, 0, 0,
                    D_0019C038);
    object->f0->f10(object, target, x + 5.0f, y + 5.0f, 0xFFBBBBBB, (char *)&text, 14, 12, 0, D_0019C038);
}
