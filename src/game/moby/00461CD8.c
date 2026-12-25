/* cflags: */
/* C from the PAL source src/pal/game/moby/00462518.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game_data.h"

typedef struct Type1 {
    u8 unk0[0xC];
    u8 fC;
    u8 fD;
    u8 unkE[2];
    s32 f10;
    u8 unk14[8];
    s32 f1C;
    u8 unk20[8];
    s32 f28;
    u8 unk2C[0x18];
    u16 f44;
    u8 f46;
    u8 f47;
    s32 f48[1];
} Type1;

typedef struct Moby {
    u8 unk0[0x20];
    u8 f20;
    u8 unk21[3];
    Type1 *f24;
    u8 unk28[0xE];
    u16 f36;
    u8 unk38[0xC8];
} Moby;

extern Moby *moby_array;
extern Moby *moby_list_end;

/* Copies the settings of src into dst, then syncs flag 0x8 of every live moby that uses dst. */
void func_00461CD8(Type1 *dst, Type1 *src) {
    s32 i;
    Moby *m;

    if (src == 0 || dst == 0) {
        return;
    }
    dst->fC = src->fC;
    dst->fD = src->fD;
    dst->f10 = src->f10;
    dst->f1C = src->f1C;
    dst->f28 = src->f28;
    dst->f44 = src->f44;
    dst->f47 = (src->f47 & ~8) | (dst->f47 & 8);
    dst->f46 = src->f46;
    for (i = 0; i < src->fC; i++) {
        dst->f48[i] = src->f48[i];
    }
    for (m = moby_array; m < moby_list_end; m++) {
        if (m->f24 != 0 && m->f20 < 0xFD && m->f24 == dst) {
            u16 *flags = &m->f36;
            if (*flags & 8) {
                if (!(dst->f47 & 8)) {
                    *flags &= ~8;
                }
            } else if (dst->f47 & 8) {
                *flags |= 8;
            }
        }
    }
}
