/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/levels.h"

typedef struct { u8 pad0[0x1A4]; u32 f1A4; } Pad;
typedef struct {
    u8 pad0[0xA0];
    vu0_q fA0;
    u8 padB0[0x2F00 - 0xB0];
    Pad *f2F00;
} Player;
typedef struct { u8 pad0[0xBE]; u8 fBE; } Owner;
typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0x6A - 0x21];
    s16 f6A;
    u8 pad6C[0xB8 - 0x6C];
    Owner *fB8;
    u8 padBC[0xBE - 0xBC];
    u8 fBE;
} Moby;
typedef struct { u8 pad0[0x20]; u8 f20; } Master;
typedef struct { s32 f0; u8 pad4[0x18]; } Slot;

static __inline__ s32 first_run(Moby *m) {
    u8 f = m->fBE;
    if ((f ^ 1) & 1) {
        m->fBE = f | 1;
        return 1;
    }
    return 0;
}
extern Player *D_003660F8[];
extern Slot D_003D7DC8[];
extern u8 D_L01_00222B98[4];
extern void func_0046C6B0(Moby *);
extern s32 func_0047C138(s32, s32, s32);
extern void func_00474368(Moby *, s32, s32);
extern s32 func_00453D50(s16 *);
extern void func_00449A28(void *, void (*)(void), Moby *);
extern void ring_pickup_draw(void);

/* Update of the ring pickup: a hero within 5 units who presses the prompted button starts it,
   250 frames later it sets bit 2 of its owner's flags, and it draws its rings every frame. It is
   deleted when its owner is in state 0xFD. */
void func_L02_004C1CB8(Moby *moby) {
    s32 i;
    Player *hero;
    Player **slot;
    vu0_q distance_squared[1];

    if (((Master *)moby->fB8)->f20 == 0xFD) {
        func_0046C6B0(moby);
        return;
    }
    switch (moby->f20) {
    case 0:
        hero = D_003660F8[0];
        for (i = 0; i < 10; i++, hero = D_003660F8[i]) {
            if (hero != 0) {
                vu0_q d = vu0_sum_xy(vu0_square(vu0_sub_xyz(hero->fA0, moby->f10)));

                distance_squared[0] = d;
                if (vu0_read_x(d) < 25.0f) {
                    func_0047C138(i, 0x10, 0x3500);
                    if (D_003D7DC8[i].f0 == 0x10 && (hero->f2F00->f1A4 & 0x10)) {
                        func_00474368(moby, 1, -1);
                    }
                }
            }
        }
        break;
    case 1: {
        if (first_run(moby)) {
            moby->f6A = 250;
        }
        if (func_00453D50(&moby->f6A)) {
            moby->fB8->fBE |= 4;
        }
        break;
    }
    }
    func_00449A28(D_L01_00222B98, ring_pickup_draw, moby);
}
