/* cflags: @ee296 @eeas -O2 -G0 -mno-split-addresses -fno-gcse */
#include "common.h"

typedef struct Type2 {
    u8 pad0[0x7C];
    f32 (*f7C)(void *, s32, s32);
} Type2;

typedef struct Type1 {
    u8 pad0[0xB0];
    Type2 *fB0;
    u8 pad1[0xB8 - 0xB4];
    char fB8[0x2C0 - 0xB8];
    s32 f2C0;
    u8 pad2[0x2DC - 0x2C4];
    s32 f2DC;
    s32 f2E0;
    u8 pad3[0x4E4 - 0x2E4];
    f32 f4E4;
} Type1;

extern char *func_0011AFC8(char *, char *, s32);
extern void func_01EFBFB4(u8 *p);

/* Resets arg0, copies the text in, stores its length, then steps f2DC back from the end while the measured width stays under f4E4. */
void func_01EFC598(Type1 *arg0, char *arg1, s32 arg2) {
    f32 w;
    void *fn;
    void *fn2;

    func_01EFBFB4((u8 *)arg0);
    func_0011AFC8(arg0->fB8, arg1, 0x200);
    arg0->f2C0 = arg2;
    arg0->f2E0 = arg2;
    fn = arg0->fB0;
    fn = ((Type2 *)fn)->f7C;
    w = ((f32 (*)(void *, s32, s32))fn)(arg0, 0, arg2);
    if (arg0->f2C0 > 0 && arg0->f4E4 < w) {
        arg0->f2DC = arg0->f2C0;
        do {
            arg0->f2DC--;
            fn2 = arg0->fB0;
            fn2 = ((Type2 *)fn2)->f7C;
            w = ((f32 (*)(void *, s32, s32))fn2)(arg0, arg0->f2DC, arg0->f2C0);
        } while (w < arg0->f4E4);
    }
}
