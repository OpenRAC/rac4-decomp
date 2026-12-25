/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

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
extern Player *D_00362C78[];
extern Slot D_003AFB48[];
extern u8 D_00222518[4];
extern void moby_delete(Moby *);
extern s32 func_0047B7F8(s32, s32, s32);
extern void moby_set_state(Moby *, s32, s32);
extern s32 func_00453538(s16 *);
extern void callback_list_append(void *, void (*)(void), Moby *);
extern void ring_pickup_draw(void);

/* Update of the ring pickup: a hero within 5 units who presses the prompted button starts it,
   300 frames later it sets bit 2 of its owner's flags, and it draws its rings every frame. It is
   deleted when its owner is in state 0xFD. */
void func_L02_004C00F0(Moby *moby) {
    s32 i;
    Player *hero;
    vu0_q distance_squared[1];

    if (((Master *)moby->fB8)->f20 == 0xFD) {
        moby_delete(moby);
        return;
    }
    switch (moby->f20) {
    case 0:
        hero = D_00362C78[0];
        for (i = 0; i < 10; i++, hero = D_00362C78[i]) {
            if (hero != 0) {
                vu0_q d = vu0_sum_xy(vu0_square(vu0_sub_xyz(hero->fA0, moby->f10)));

                distance_squared[0] = d;
                if (vu0_read_x(d) < 25.0f) {
                    func_0047B7F8(i, 0x10, 0x3500);
                    if (D_003AFB48[i].f0 == 0x10 && (hero->f2F00->f1A4 & 0x10)) {
                        moby_set_state(moby, 1, -1);
                    }
                }
            }
        }
        break;
    case 1: {
        if (first_run(moby)) {
            moby->f6A = 300;
        }
        if (func_00453538(&moby->f6A)) {
            moby->fB8->fBE |= 4;
        }
        break;
    }
    }
    callback_list_append(D_00222518, ring_pickup_draw, moby);
}
