#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct StoredMoby {
    /* 0x00 */ void *owner;
    /* 0x04 */ u8 f4;
    /* 0x05 */ u8 f5;
    /* 0x06 */ u8 f6;
    /* 0x07 */ u8 f7;
    /* 0x08 */ u16 f8;
    /* 0x0A */ u16 fA;
    /* 0x0C */ u8 *fC;
    /* 0x10 */ s16 class_id;
    /* 0x12 */ u8 f12[6];
    /* 0x18 */ s32 f18;
    /* 0x1C */ s32 f1C;
    /* 0x20 */ s32 f20;
    /* 0x24 */ s32 f24;
    /* 0x28 */ s32 f28;
    /* 0x2C */ f32 f2C;
    /* 0x30 */ u128 position;
    /* 0x40 */ u128 rotation;
} StoredMoby;

typedef struct Type2 {
    void *(*f0)(void *);
    s32 f4[5];
    void (*f18)(void *, void *);
} Type2;

extern void *func_00595D00(void *);
extern void *func_00595D70(void *);
extern void *func_005A16E8(void *);
extern s32 func_L00_005C8CF0(s32);
extern void **func_L00_005C8EB8(void *);
extern Type2 *func_L00_005DEBD0(s32, s32, s32);
extern s32 moby_list_add(void *, void *);
extern s32 func_L01_0056D9B0(s32);
extern u8 *func_L01_00588BC0(s32);
extern StoredMoby squad_stored_mobys[];

/* Releases every stored moby record of the squad: restores the flags of a live moby, or creates
   a new moby from the record with its position, rotation and state, adds it back to the squad
   and marks the squad restored. */
void func_L01_0056BC58(u8 *squad) {
    StoredMoby *record;
    u8 *moby;
    u8 *sub;
    u8 *r;
    Type2 *tbl;
    s32 i;
    s32 j;

    if (squad == 0) {
        return;
    }
    if (*(s32 *)(squad + 8) == -1) {
        return;
    }
    if (func_L01_0056D9B0(*(s32 *)(squad + 8)) == 0) {
        return;
    }
    for (i = 0; i < 0x80; i++) {
        record = &squad_stored_mobys[i];
        if (record->owner != squad) {
            continue;
        }
        if (record->f5 != 0) {
            moby = record->fC;
            if (record->f6 != 0) {
                *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
            }
            *(u16 *)(moby + 0x34) = record->f8;
            {
                u8 *m = func_00595D00(moby);
                if (m != 0) {
                    sub = *(u8 **)(m + 0x5C);
                    if (sub != 0) {
                        if (record->f7 != 0) {
                            *(s32 *)(sub + 0x98) = *(s32 *)(*(u8 **)(sub + 0x24) + 0x10);
                        }
                        *(u16 *)(*(u8 **)(m + 0x5C) + 0x34) = record->fA;
                    }
                }
            }
            record->owner = 0;
            {
                Type2 *t = func_L00_005DEBD0(func_L00_005C8CF0(record->class_id), 0xE, 0x1C);
                if (t != 0 && t->f0 != 0) {
                    u8 *q = t->f0(moby);
                    if (q != 0) {
                        q[0x4C] = 1;
                    }
                }
            }
        } else {
            moby = func_L01_00588BC0(func_L00_005C8CF0(record->class_id));
            if (moby == 0) {
                continue;
            }
            tbl = func_L00_005DEBD0(func_L00_005C8CF0(record->class_id), 0xE, 0x1C);
            record->owner = 0;
            *(u128 *)(moby + 0x10) = record->position;
            *(u128 *)(moby + 0xF0) = record->rotation;
            if (tbl != 0 && tbl->f0 != 0) {
                r = tbl->f0(moby);
                if (r != 0) {
                    u8 *dst;
                    u8 *src;
                    j = 0;
                    dst = r + 0x44;
                    src = record->f12;
                    do {
                        dst[j] = src[j];
                        j++;
                    } while (j < 6);
                    *(s32 *)(r + 0x24) = record->f18;
                    *(s32 *)(r + 0x28) = record->f1C;
                    *(s32 *)(r + 0x2C) = record->f20;
                    *(s32 *)(r + 0x30) = record->f24;
                    *(s32 *)(r + 0x34) = record->f28;
                    r[0x4D] = record->f4;
                    r[0x4C] = 1;
                }
            }
            {
                u8 *a = func_005A16E8(moby);
                if (a != 0) {
                    *(f32 *)(a + 0x38) = record->f2C;
                }
            }
            if (*(f32 *)(squad + 0x400) > 0.0f) {
                u8 *b = func_00595D70(moby);
                if (b != 0) {
                    *(f32 *)(b + 0x28) = *(f32 *)(squad + 0x400);
                }
            }
            tbl->f18(moby, record);
        }
        {
            void **p = func_L00_005C8EB8(moby);
            if (p != 0) {
                *p = squad;
            }
        }
        moby_list_add(squad + 0xD0, moby);
        *(u16 *)(squad + 2) = *(u16 *)(squad + 2) - 1;
    }
    squad[0x3E1] = 1;
}
