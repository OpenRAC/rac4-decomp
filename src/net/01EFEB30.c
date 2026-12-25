/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct {
    u8 f0[0x100];
    char f100[0x80];
    s32 f180;
} Entry_1EFEB30;

typedef struct {
    u8 pad0[0x2E4];
    Entry_1EFEB30 entry[64];
} Obj_1EFEB30;

extern s32 func_0011A518(void *, s32, s32);
extern char *func_0011A9EC(char *, char *);
extern char D_0019DA58[];

/* Resets the 64 entries: zeroes each one's buffer, gives it the default name and clears its value. row is obj moved on by i entries. */
void func_01EFEB30(Obj_1EFEB30 *obj) {
    s32 i;

    for (i = 0; i < 64; i++) {
        Obj_1EFEB30 *row = (Obj_1EFEB30 *)(i * sizeof(Entry_1EFEB30) + (u32)obj);

        func_0011A518(row->entry[0].f0, 0, sizeof(row->entry[0].f0));
        func_0011A9EC(row->entry[0].f100, D_0019DA58);
        obj->entry[i].f180 = 0;
    }
}
