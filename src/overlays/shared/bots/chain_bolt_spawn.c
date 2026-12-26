/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    s32 target;
    s32 f4;
    s32 f8;
    s32 fC;
    vu0_q speed;
    vu0_q trail_points[30];
} Vars;

typedef struct {
    u8 pad0[0x20];
    vu0_q f20;
} Point;

typedef struct {
    u8 pad0[0x24];
    f32 scale;
} Class;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[4];
    Class *class_data;
    u8 pad28[8];
    u8 f30;
    u8 pad31;
    s16 f32;
    u8 pad34[4];
    u64 light_word;
    u8 pad40[0x30];
    f32 scale;
    u8 pad74[0x38];
    Vars *pvars;
    u8 padB0[8];
    struct Moby *parent;
} Moby;

extern Moby *moby_spawn(s32, s32);
extern s32 chain_bolt_find_target(Moby *);

/* Stores a place in a row of the trail, its w cleared. */
static __inline__ void set_point(Point *row, const vu0_q *place) {
    row->f20 = *place;
    row->f20 = vu0_set_w(row->f20, vu0_w_bits(0));
}

/* Makes a trail object for its owner and fills the thirty points of the trail with the start place. */
Moby *chain_bolt_spawn(Moby *owner, vu0_q place, vu0_q speed) {
    Moby *moby = moby_spawn(0x26F1, 0x200);
    Vars *vars;
    s32 i;

    if (moby != NULL) {
        vars = moby->pvars;
        moby->f32 = 0x40;
        moby->f30 = 0xFF;
        moby->light_word = owner->light_word;
        moby->parent = owner;
        moby->position = place;
        vars->speed = speed;
        vars->target = chain_bolt_find_target(moby);
        for (i = 0; i < 30; i++) {
            set_point((Point *)&((vu0_q *)vars)[i], &place);
        }
        vars->f4 = 0;
        vars->f8 = 1;
        moby->scale = moby->class_data->scale * 1.5f;
    }
    return moby;
}
