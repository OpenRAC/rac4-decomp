/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

struct FlailChainVars;

typedef struct Class {
    u8 pad00[0x24];
    f32 scale;
} Class;

typedef struct Moby {
    u8 pad00[0x24];
    Class *cls;
    u8 pad28[0x10];
    s64 light_word;
    u8 pad40[0x30];
    f32 scale;
    u8 pad74[0x38];
    struct FlailChainVars *vars;
    u8 padB0[8];
    struct Moby *owner;
} Moby;

typedef struct {
    u8 pad0000[0x26E4];
    s32 inventory;
    u8 pad26E8[0x808];
    Moby *moby;
} Hero;

typedef struct FlailChainVars {
    vu0_q places[24];
    vu0_q previous_places[20];
    u8 pad2C0[0x320 - 0x2C0];
    f32 *length;
    f32 *lengthBefore;
    u8 joint;
    u8 pad329[0x33C - 0x329];
    Moby *end;
    f32 size;
    Hero *hero;
    u8 pad348[0x374 - 0x348];
    s32 f374;
} FlailChainVars;

extern f32 D_003A6850[];
extern void moby_joint_world_matrix(Moby *, s32, vu0_q *);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern Moby *moby_spawn(s32, s32);
extern void moby_copy_placement(void *, void *);
extern s16 weapon_get_level(s32, s32);
extern void weapon_set_upgraded_appearance(void *, s32, s32);

/* The point a moved by b. */
static __inline__ vu0_q moved(const vu0_q *a, const vu0_q *b) {
    return vu0_add_xyz(*a, *b);
}

/* Sets up a chain: twenty links in a row from the hand of its owner, and the object at its end. */
void flail_chain_init(Moby *moby) {
    FlailChainVars *vars = moby->vars;
    vu0_q m[4];
    vu0_q step;
    vu0_q place;
    s32 i;

    moby_joint_world_matrix(moby->owner, vars->joint, m);
    moby_joint_world_position(moby, 0, &place);
    vars->previous_places[0] = vars->places[0] = place;
    step = vu0_resize_copy(m[0], D_003A6850[0]);
    for (i = 1; i < 20; i++) {
        vu0_q *at = &vars->places[i];
        at[24] = at[0] = moved(&at[-1], &step);
    }
    vars->length = vars->lengthBefore = D_003A6850;
    vars->end = moby_spawn(0x210B, 0);
    moby_copy_placement(vars->end, moby);
    vars->end->light_word = vars->hero->moby->light_word;
    weapon_set_upgraded_appearance(moby, 15, weapon_get_level(vars->hero->inventory, 15));
    vars->end->scale = vars->end->cls->scale * 2.75f;
    vars->size = 2.75f;
    vars->f374 = -1;
}
