/* cflags: @ee296 @eeas -O2 -G0 -mno-split-addresses -fno-gcse */
#include "common.h"
#include "names/core.h"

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

extern char *libc_strncpy(char *, char *, s32);
extern void func_01EFBFB4(u8 *p);

/* Resets the text input, copies the text in, and moves the start of the visible window back from
   the end while the text still fits the box. */
void func_01EFC598(Type1 *tag, char *text, s32 length) {
    f32 width;
    void *fn;
    void *fn2;

    func_01EFBFB4((u8 *)tag);
    libc_strncpy(tag->fB8, text, 0x200);
    tag->f2C0 = length;
    tag->f2E0 = length;
    fn = tag->fB0;
    fn = ((Type2 *)fn)->f7C;
    width = ((f32 (*)(void *, s32, s32))fn)(tag, 0, length);
    if (tag->f2C0 > 0 && tag->f4E4 < width) {
        tag->f2DC = tag->f2C0;
        do {
            tag->f2DC--;
            fn2 = tag->fB0;
            fn2 = ((Type2 *)fn2)->f7C;
            width = ((f32 (*)(void *, s32, s32))fn2)(tag, tag->f2DC, tag->f2C0);
        } while (width < tag->f4E4);
    }
}
