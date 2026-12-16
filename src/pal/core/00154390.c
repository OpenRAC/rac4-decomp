/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

typedef struct {
    u8 b[12];
    u16 fC;
    u16 fE;
} Item;

typedef struct {
    u8 pad0[4];
    s16 f4;
    u8 pad6[0xA];
    s32 f10;
    u8 pad14[8];
    s32 f1C;
    u8 f20;
    u8 f21;
    u8 pad22[2];
    u16 f24;
    u16 f26;
    Item items[10];
    Item fC8;
    u64 fD8;
    u8 fE0[0x20];
    s32 f100;
    u8 f104[0xC];
} Entry;

typedef struct {
    u8 pad0[0x2C];
    s32 f2C;
    u8 pad30[0x10];
    s32 f40;
    s32 f44;
    u8 pad48[0x18];
    s32 f60;
    u8 pad64[0xC];
    u64 f70;
    s32 f78;
    s32 f7C;
    u64 (*f80)(void);
    s32 f84;
    Entry e[4];
} Type1;

typedef struct {
    u16 f0;
    u16 f2;
    Item items[1];
} Out;

extern Type1 D_1BCC28;
extern void func_00126BC0(s32);
extern s32 func_00126BE0(s32);
extern s32 func_00154010(void *arg0);
extern void func_00154058(u8 *a0);

/* Copies the pending items of entry arg0 - 1 to arg1 under the semaphore, or resends the last one as state 3 when its timer expired. */
s32 func_00154390__pal(s32 arg0, Out *arg1) {
    Entry *e;
    s32 ret;
    u64 now;
    s32 i;

    arg0--;
    if (arg0 > D_1BCC28.f40 || arg0 < 0 || arg1 == NULL) {
        return 0x80000004;
    }
    e = &D_1BCC28.e[arg0];
    switch (e->f1C) {
    case 4:
        ret = 1;
        break;
    case 1:
    case 2:
        ret = 0x8000000F;
        break;
    case 6:
        ret = 0x80000006;
        break;
    default:
        ret = 0x80000000;
        break;
    }
    if (ret != 1) {
        return ret;
    }
    if (e->f10 != 0) {
        return e->f10;
    }
    now = D_1BCC28.f80();
    func_00126BE0(D_1BCC28.f2C);
    arg1->f2 = e->f26;
    if (e->f26 != 0) {
        for (i = 0; i < e->f26; i++) {
            arg1->items[i] = e->items[i];
        }
        e->fC8 = e->items[e->f26 - 1];
        e->fD8 = now + D_1BCC28.f78;
    } else if (D_1BCC28.f60 != 0 && e->fC8.fC == 1 && now >= e->fD8
               && func_00154010(&e->fC8) == 0) {
        arg1->items[0] = e->fC8;
        arg1->f2 = 1;
        arg1->items[0].fC = 3;
        e->fD8 = now + D_1BCC28.f70;
    }
    arg1->f0 = 0;
    func_00154058((u8 *)e);
    func_00126BC0(D_1BCC28.f2C);
    return 0;
}
