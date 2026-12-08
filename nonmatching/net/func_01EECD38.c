/* cflags: -mno-split-addresses */
/* SIZE ours 416 / disc 468: counter reloads and drawing-call setup differ.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_01EECD38 nonmatching/net/func_01EECD38.c --diff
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
} Type3;

extern u32 D_0016E3AC;
extern Type3 D_0019BF90[];
extern char D_0019BFA0[];
extern char D_0019BFA8[];
extern char D_0019BFB0[];
extern char D_0019BFB8[];
extern char *func_0011A5D0(char *, const char *);

void func_01EECD38(Type1 *object, void *target, f32 x, f32 y, f32 width, f32 height) {
    Type3 text;
    u32 count = ++D_0016E3AC;

    text.f0 = D_0019BF90[0].f0;
    text.f8 = D_0019BF90[0].f8;
    if (count > 15 && count < 30) {
        func_0011A5D0((char *)&text, D_0019BFA0);
    } else if (count > 30 && count < 45) {
        func_0011A5D0((char *)&text, D_0019BFA8);
    } else if (count > 45 && count < 60) {
        func_0011A5D0((char *)&text, D_0019BFB0);
    } else {
        if (count > 60) {
            count = 0;
        }
        D_0016E3AC = count;
    }
    object->f0->f44(object, target, x, y, width, height, 1000000.0f,
                    0xFF000000, 0xFF0000FF, 2, 0, 0, D_0019BFB8);
    object->f0->f10(object, target, x + 5.0f, y + 5.0f,
                    0xFFBBBBBB, (char *)&text, 14, 12, 0, D_0019BFB8);
}
