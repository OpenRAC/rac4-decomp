/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"

typedef struct {
    u8 f0[0x100];
    char f100[0x80];
    s32 f180;
} Entry_1EFEB30;

typedef struct {
    u8 pad0[0x2E4];
    Entry_1EFEB30 entry[64];
} Obj_1EFEB30;

extern s32 libc_memset(void *, s32, s32);
extern char *libc_strcpy(char *, char *);
extern char D_0019DA58[];

/* Resets the 64 entries: zeroes each one's buffer, gives it the default name and clears its value. row is obj moved on by i entries. */
void func_01EFEB30(Obj_1EFEB30 *obj) {
    s32 i;

    for (i = 0; i < 64; i++) {
        Obj_1EFEB30 *row = (Obj_1EFEB30 *)(i * sizeof(Entry_1EFEB30) + (u32)obj);

        libc_memset(row->entry[0].f0, 0, sizeof(row->entry[0].f0));
        libc_strcpy(row->entry[0].f100, D_0019DA58);
        obj->entry[i].f180 = 0;
    }
}
