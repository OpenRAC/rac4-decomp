/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/core.h"

typedef struct {
    char f0[0x100];
    char f100[0x80];
    s32 f180;
} Type1;

typedef struct {
    u8 f0[0x2E4];
    Type1 f2E4[64];
} Type2;

extern void *libc_memset(void *, s32, u32);
extern char *libc_strcpy(char *, const char *);
extern char D_0019DAD8[];

// Clear the 64 records: zero the first buffer, copy the default text into the second and reset the counter.
void func_01EFEB30__pal(Type2 *arg0)
{
    s32 i;

    for (i = 0; i < 64; i++) {
        libc_memset((void *)(i * 0x184 + (u32)arg0 + 0x2E4), 0, 0x100);
        libc_strcpy((char *)(i * 0x184 + (u32)arg0 + 0x3E4), D_0019DAD8);
        arg0->f2E4[i].f180 = 0;
    }
}
