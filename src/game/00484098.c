/* cflags: -O2 -G8 -fopt-stack @divpad */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u32 f0;
    u8 f4;
    u8 pad5;
    u8 f6;
    u8 f7;
    s32 f8;
    f32 fC;
    f32 f10;
} Entry;

typedef struct {
    u8 pad0[4];
    Entry *f4;
} Seq;

typedef struct {
    u8 pad0[0x18];
    Seq *f18;
} Anim;

typedef struct {
    u8 pad0[0xC];
    u8 count;
    u8 padD[0x48 - 0xD];
    Anim *anims[1];
} Class;

typedef struct {
    u8 pad0[0x24];
    Class *cls;
    u8 pad28[0x34 - 0x28];
    u16 mode_flags;
    u8 pad36[0x54 - 0x36];
    u8 current;
    u8 pad55[0xF8 - 0x55];
    f32 yaw;
} Moby;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 padC[0x18 - 0xC];
    s32 f18;
    s32 f1C;
    s16 f20;
    s16 f22;
    f32 f24;
    f32 f28;
    u8 pad2C[4];
    u8 f30;
    u8 pad31[3];
    u8 f34;
    u8 pad35[0x40 - 0x35];
    s32 f40;
    s32 f44;
    u8 pad48[0x5C - 0x48];
    s32 f5C;
    s32 f60;
    u8 pad64[0xB8 - 0x64];
    s32 fB8;
    s32 fBC;
    u8 padC0[0xD0 - 0xC0];
    f32 fD0;
    f32 fD4;
    u8 padD8[4];
    s32 fDC;
    u8 padE0[0xF8 - 0xE0];
    s32 fF8;
    s32 fFC;
    u8 pad100[4];
    f32 f104;
    s16 f108;
    u8 pad10A[0x120 - 0x10A];
    u128 f120;
    u128 f130;
    u128 f140;
    u128 f150;
    u8 pad160[0x1A0 - 0x160];
    u64 f1A0;
    u64 f1A8;
} State;

extern State *moby_get_motion_vars(Moby *);
extern void moby_set_anim_frame(Moby *, s32, f32);

/* Sets the object's default state values, fixes up each animation's sound entry once and collects the entry flags; returns 0 if the object has no state. */
s32 func_00484098(Moby *moby) {
    State *s;
    Entry *e;
    s32 i;
    f32 height;

    s = moby_get_motion_vars(moby);
    if (s == NULL) {
        return 0;
    }
    moby->mode_flags |= 0x100;
    s->f8 = 0x3F;
    s->f30 = 1;
    s->f0 = 0x3278;
    s->f4 = 0x800;
    s->f104 = 1.0f;
    s->fDC = 0;
    s->fBC = 0;
    s->fB8 = 0;
    s->f5C = 0;
    s->f60 = -1;
    s->f20 = 0;
    s->f22 = 0;
    s->f108 = 0;
    height = moby->yaw;
    s->fD4 = height;
    s->fD0 = height;
    s->f1A0 = -1;
    s->f34 = 0xA;
    s->f1A8 = -1;
    s->fFC = -1;
    s->f18 = 0x395B;
    s->f1C = 0x2003;
    s->f28 = 1.0471976f;
    s->f24 = 20.0f;
    s->f40 = 0;
    s->f44 = 0;
    s->fF8 = 0;
    qzero_r(&s->f130);
    qzero_r(&s->f120);
    qzero_r(&s->f150);
    qzero_r(&s->f140);
    for (i = 0; i < moby->cls->count; i++) {
        e = moby->cls->anims[i]->f18->f4;
        if (e != NULL) {
            if (moby->cls->anims[moby->current]->f18->f4 == NULL) {
                moby_set_anim_frame(moby, i, 0.0f);
            }
            if (!(e->f8 & (1 << 31))) {
                e->f8 |= (1 << 31);
                e->f10 = e->f10 / 60.0f;
                e->fC = fabs_asm(e->fC / 60.0f);
            }
            if ((e->f0 & 0xFF0000FF) == 0x01000000) {
                s->f4 |= 0x10000;
            }
            if (e->f4 == 1) {
                s->f4 |= 1;
            } else if ((u8)(e->f4 - 2) < 2) {
                s->f4 |= 2;
            }
            if (e->f6 == 2) {
                s->f4 |= 0x2000;
            } else if (e->f6 == 3) {
                s->f4 |= 0x4000;
            } else if (e->f6 == 4) {
                s->f4 |= 0x8000;
            }
        }
    }
    return 1;
}
