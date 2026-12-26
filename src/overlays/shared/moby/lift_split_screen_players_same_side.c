#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_05.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0xA0];
    vu0_q position;
} Hero;

typedef struct {
    vu0_q rows[3];
    struct {
        f32 x, y, z, w;
    } position;
    u8 pad40[0x40];
} Cuboid;

typedef struct {
    u8 pad0[0xA0];
    s32 fA0;
    s32 fA4;
} LiftVars;

typedef struct {
    u8 pad00[0xAC];
    LiftVars *data;
} Moby;

extern Hero *local_hero_get(s32);
extern s32 is_multiplayer;
extern s32 local_play_mode;
extern Cuboid *level_cuboids;


/* The height of one of the level's points. */
static __inline__ f32 height(s32 i) {
    const Cuboid *point = &level_cuboids[i];

    return point->position.z;
}

/* In one game mode, returns whether both players are on the same side of the height halfway between
   two of the level's points. */
s32 lift_split_screen_players_same_side(Moby *moby) {
    f32 middle;
    Hero *p0;
    Hero *p1;
    u8 first;
    s32 second;
    s32 same;
    LiftVars *data;

    if (is_multiplayer != 0 || local_play_mode != 1) {
        return 0;
    }
    data = moby->data;
    middle = (height(data->fA0) + height(data->fA4)) * 0.5f;
    p0 = local_hero_get(0);
    p1 = local_hero_get(1);
    first = middle < vu0_lane_z(p0->position);
    second = middle < vu0_lane_z(p1->position);
    same = first != 0;
    if (second) {
        return same;
    }
    return !same;
}
