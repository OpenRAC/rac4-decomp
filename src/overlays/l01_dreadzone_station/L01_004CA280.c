#include "common.h"

extern s32 D_003AB2E0[];

typedef struct {
    s32 id;
    s32 val;
} Pair;

typedef struct {
    char pad0[0x20];
    Pair own[8];
    char pad60[4];
    u8 flag;
} Obj;

/* looks up a value for a short id in two tables */
s32 func_L01_004CA280(void *a0, void *a1) {
    Obj *p = *(Obj **)((char *)a0 + 0xAC);
    s32 r = 1;
    s32 i;
    u16 id;
    s32 key;
    if (a1 == 0) {
        return 0;
    }
    id = *(u16 *)((char *)a1 + 0xBC);
    if (p->flag != 0) {
        for (i = 0; i < 14; i++) {
            if (((Pair *)D_003AB2E0)[i].id == (s16)id) {
                r = ((Pair *)D_003AB2E0)[i].val;
                i = 14;
            }
        }
    }
    key = (s16)id;
    for (i = 0; i < 8; i++) {
        if (p->own[i].id == key) {
            r = p->own[i].val;
            i = 8;
        }
    }
    return r;
}
