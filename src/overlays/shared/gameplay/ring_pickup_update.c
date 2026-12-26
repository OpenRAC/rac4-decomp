/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_02.h"
#include "names/levels.h"

typedef struct { u8 pad0[0x1A4]; u32 pressed_buttons; } Pad;
typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
    u8 padB0[0x2F00 - 0xB0];
    Pad *pad;
} Player;
typedef struct { u8 pad0[0xBE]; u8 fBE; } Owner;
typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x6A - 0x21];
    s16 state_frames;
    u8 pad6C[0xB8 - 0x6C];
    Owner *parent;
    u8 padBC[0xBE - 0xBC];
    u8 fBE;
} Moby;
typedef struct { u8 pad0[0x20]; u8 state; } Master;
typedef struct { s32 f0; u8 pad4[0x18]; } Slot;

static __inline__ s32 first_run(Moby *m) {
    u8 f = m->fBE;
    if ((f ^ 1) & 1) {
        m->fBE = f | 1;
        return 1;
    }
    return 0;
}
extern Player *hero_list[];
extern Slot D_003AFB48[];
extern u8 D_00222518[4];
extern void moby_delete(Moby *);
extern s32 prompt_claim(s32, s32, s32);
extern void moby_set_state(Moby *, s32, s32);
extern s32 timer_tick_halfword(s16 *);
extern void callback_list_append(void *, void (*)(void), Moby *);
extern void ring_pickup_draw(void);

/* Update of the ring pickup: a hero within 5 units who presses the prompted button starts it,
   300 frames later it sets bit 2 of its owner's flags, and it draws its rings every frame. It is
   deleted when its owner is in state 0xFD. */
void ring_pickup_update(Moby *moby) {
    s32 i;
    Player *hero;
    vu0_q distance_squared[1];

    if (((Master *)moby->parent)->state == 0xFD) {
        moby_delete(moby);
        return;
    }
    switch (moby->state) {
    case 0:
        hero = hero_list[0];
        for (i = 0; i < 10; i++, hero = hero_list[i]) {
            if (hero != 0) {
                vu0_q d = vu0_sum_xy(vu0_square(vu0_sub_xyz(hero->position, moby->position)));

                distance_squared[0] = d;
                if (vu0_read_x(d) < 25.0f) {
                    prompt_claim(i, 0x10, 0x3500);
                    if (D_003AFB48[i].f0 == 0x10 && (hero->pad->pressed_buttons & 0x10)) {
                        moby_set_state(moby, 1, -1);
                    }
                }
            }
        }
        break;
    case 1: {
        if (first_run(moby)) {
            moby->state_frames = 300;
        }
        if (timer_tick_halfword(&moby->state_frames)) {
            moby->parent->fBE |= 4;
        }
        break;
    }
    }
    callback_list_append(D_00222518, ring_pickup_draw, moby);
}
