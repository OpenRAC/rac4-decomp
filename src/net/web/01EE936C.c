/* cflags: @ee296 -Os -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/core.h"

extern s32 libc_strcmp(void *, const u8 *);
extern void func_01EE8044(void *arg0, s32 arg1);
extern s32 func_01EF3E04(s32 arg0);
extern u8 D_0019B6E8[];

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x6358];
    u8 *f6358;
};

typedef struct Type2 Type2;
struct Type2 {
    char _p0[0x9C];
    s32 f9C;
};

/* Scans up to 256 table entries for a unique name match and marks that entry before calling func_01EE8044. */
void func_01EE936C(Type1 *arg0) {
    s32 *base;
    s32 *slot;
    s32 value;
    s32 i;
    s32 found;
    s32 multiple;
    Type2 *entry;
    const u8 *name;

    i = 0;
    found = -1;
    multiple = 0;
    base = (s32 *)(arg0->f6358 + 8);
    slot = base;
    goto test;
next:
    i++;
test:
    if (i < 0x100) {
        value = *slot++;
        if (value != 0) {
            name = (const u8 *)func_01EF3E04(value);
            if (libc_strcmp(D_0019B6E8, name) != 0) {
                goto next;
            }
            if (found == -1) {
                found = i;
                goto next;
            }
            multiple = 1;
        }
    }
    if (multiple == 0 && found != -1) {
        entry = (Type2 *)base[found];
        entry->f9C = 1;
        func_01EE8044(arg0, (s32)entry);
    }
}
