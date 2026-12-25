/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    vu0_q f10;
    vu0_q f20[30];
} Vars;

typedef struct {
    u8 pad0[0x20];
    vu0_q f20;
} Point;

typedef struct {
    u8 pad0[0x24];
    f32 f24;
} Class;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[4];
    Class *f24;
    u8 pad28[8];
    u8 f30;
    u8 pad31;
    s16 f32;
    u8 pad34[4];
    u64 f38;
    u8 pad40[0x30];
    f32 f70;
    u8 pad74[0x38];
    Vars *fAC;
    u8 padB0[8];
    struct Moby *fB8;
} Moby;

extern Moby *moby_spawn(s32, s32);
extern s32 func_L01_0049BF18(Moby *);

/* Stores a place in a row of the trail, its w cleared. */
static __inline__ void set_point(Point *row, const vu0_q *place) {
    row->f20 = *place;
    row->f20 = vu0_set_w(row->f20, vu0_w_bits(0));
}

/* Makes a trail object for its owner and fills the thirty points of the trail with the start place. */
Moby *func_L01_0049BAA8(Moby *owner, vu0_q place, vu0_q speed) {
    Moby *moby = moby_spawn(0x26F1, 0x200);
    Vars *vars;
    s32 i;

    if (moby != NULL) {
        vars = moby->fAC;
        moby->f32 = 0x40;
        moby->f30 = 0xFF;
        moby->f38 = owner->f38;
        moby->fB8 = owner;
        moby->f10 = place;
        vars->f10 = speed;
        vars->f0 = func_L01_0049BF18(moby);
        for (i = 0; i < 30; i++) {
            set_point((Point *)&((vu0_q *)vars)[i], &place);
        }
        vars->f4 = 0;
        vars->f8 = 1;
        moby->f70 = moby->f24->f24 * 1.5f;
    }
    return moby;
}
