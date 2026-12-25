/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"

typedef struct { u8 f0; char _p1[0x7F]; u8 f80[8]; s32 f88; } E;
extern void *libc_memset(void *, s32, u32);
/* Clears the 8 entries of the table and marks each as unused with -1. */
void func_01F08038(E *e) {
    s32 i;
    for (i = 7; i != -1; i--) {
        e->f0 = 0;
        libc_memset(e->f80, 0, 8);
        e->f88 = -1;
        e++;
    }
}
