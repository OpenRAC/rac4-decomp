/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

extern void func_01EE38C4(void **p);
extern void func_01EE4D48();

typedef struct Type3 { char pad[8]; void (*f8)(void *, s32); } Type3;
typedef struct Type4 { char pad[0xB0]; Type3 *fB0; } Type4;
typedef struct Type2 { void *f0; void *f4; Type4 *f8[256]; } Type2;
typedef struct Type1 { char pad[0x6358]; Type2 *f6358; } Type1;

/* Releases the objects in the table and frees the two buffers. */
void func_01EE9A70(Type1 *arg0) {
    s32 off;
    s32 n = 0;
    char *tab;
    if (arg0->f6358->f8[0] != 0) {
        off = 0;
    loop:
        {
            Type4 *obj = *(Type4 **)((char *)arg0->f6358 + off + 8);
            obj->fB0->f8(obj, 3);
        }
        n++;
        tab = (char *)arg0->f6358->f8;
        *(Type4 **)(tab + off) = 0;
        off += 4;
        if (n < 0x100 && *(Type4 **)(tab + off) != 0) {
            goto loop;
        }
    }
    if (arg0->f6358->f0 != 0) {
        func_01EE38C4(arg0->f6358->f0);
        arg0->f6358->f0 = 0;
    }
    if (arg0->f6358->f4 != 0) {
        func_01EE4D48(arg0->f6358->f4);
        arg0->f6358->f4 = 0;
    }
}
