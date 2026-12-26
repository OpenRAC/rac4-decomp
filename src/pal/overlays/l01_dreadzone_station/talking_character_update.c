#include "pal/player_slots.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 enterRegion, stayRegion, linkedIndex, tableIndex;
    s32 animationTimer, checkTimer, updateTimer;
    f32 angularVelocity;
    u8 pad20[0x10];
    vu0_q target;
} StationObjectState;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x10];
    u8 visible;
    u8 pad32[2];
    u16 flags;
    u8 pad36[0x33];
    u8 phase;
    u8 pad6A[0x42];
    StationObjectState *vars;
    u8 padB0[0xE];
    u8 entered;
    u8 padBF[0x31];
    union {
        vu0_q rotation;
        f32 angles[4];
    } transform;
} StationObject;

extern s32 D_0021E8A4, coop_campaign_active, game_state;
extern u32 D_00171C94[];
extern StationObject *moby_array[1];
extern s32 func_L01_004BC7A0(StationObject *);
extern s32 talking_character_play_line(StationObject *);
extern s64 talking_character_line_is_pending(StationObject *);
extern void talking_character_pick_look_point(StationObject *);
extern s32 timer_tick_pal(s32 *);
extern f32 math_atan2_pal(f32, f32);
extern s32 area_contains_any_player(s32);
extern s32 cuboid_contains_point_ntsc(s32, s32, void *);
extern s32 rand_int(s32, s32);
extern void moby_set_anim(StationObject *, s32, s32, f32);
extern void func_L01_00591BD8(u8 *, s32, s32);
/* The level entry takes pos, vel, mode in a0-a2 and the four floats
 * in f12-f15, like the resident angle helper. Its caller interleaves
 * target and vel, so keep its declaration separate. */
extern f32 angle_approach_accel_pal(f32 *pos, f32 target, f32 *vel, f32 step, f32 accel, f32 maxSpeed, s32 mode);

static inline s32 first_update(StationObject *o, u8 mask)
{
    if (!(o->entered & mask)) {
        o->entered |= mask;
        return 1;
    }
    return 0;
}

static inline s32 first_state(StationObject *o)
{
    if ((o->entered ^ 1) & 1) {
        o->entered |= 1;
        return 1;
    }
    return 0;
}

static inline void refresh_station(StationObject *o, StationObjectState *v)
{
    v->updateTimer = (s32)(rand_int(7, 9) * 50.0f);
    talking_character_pick_look_point(o);
}

static inline f32 station_angle(StationObject *o, StationObjectState *v)
{
    return math_atan2_pal(vec_x(v->target) - vec_x(o->position), vec_y(v->target) - vec_y(o->position));
}

void talking_character_update(StationObject *o)
{
    StationObjectState *v = o->vars;
    s32 i;
    u8 *player;
    f32 targetAngle;

    if (func_L01_004BC7A0(o)) return;
    if (!D_0021E8A4 && !coop_campaign_active && !(D_00171C94[0] & 0x10000000)) {
        o->visible = 0;
        o->flags |= 1;
        return;
    }
    if (game_state == 2) {
        o->visible = 0;
        o->flags |= 1;
        moby_array[0][v->linkedIndex].flags |= 1;
        moby_array[0][v->linkedIndex].visible = 0;
    } else {
        o->visible = 1;
        o->flags &= ~1;
        moby_array[0][v->linkedIndex].flags &= ~1;
        moby_array[0][v->linkedIndex].visible = 1;
    }

    switch (o->phase) {
    case 0:
        if (first_update(o, 2)) refresh_station(o, v);
        if (timer_tick_pal(&v->updateTimer)) refresh_station(o, v);
        if (area_contains_any_player(v->enterRegion)) func_L01_00591BD8((u8 *)o, 1, 1);
        break;
    case 1:
        if (first_update(o, 2)) {
            refresh_station(o, v);
            v->checkTimer = (s32)(rand_int(20, 40) * 50.0f);
        }
        if (o->state == 1) {
            if (timer_tick_pal(&v->updateTimer)) refresh_station(o, v);
            if (o->state == 1 && timer_tick_pal(&v->checkTimer) && station_angle(o, v) < 3.0f) {
                v->checkTimer = (s32)(rand_int(20, 40) * 50.0f);
                if (talking_character_play_line(o)) func_L01_00591BD8((u8 *)o, 2, -1);
            }
        }
        if (!area_contains_any_player(v->stayRegion)) func_L01_00591BD8((u8 *)o, 1, 0);
        break;
    }

    switch (o->state) {
    case 1:
        if (first_state(o)) {
            v->animationTimer = (s32)(rand_int(3, 6) * 50.0f);
            moby_set_anim(o, 0, 8, 0.0f);
        }
        if (timer_tick_pal(&v->animationTimer)) {
            v->animationTimer = (s32)(rand_int(3, 6) * 50.0f);
            moby_set_anim(o, rand_int(0, 2), 8, 0.0f);
        }
        break;
    case 2:
        if (first_state(o)) moby_set_anim(o, 3, 8, 0.0f);
        for (i = 0, player = hero_pointers[0]; i < PAL_PLAYER_SLOT_COUNT; player = hero_pointers[++i]) {
            if (player && cuboid_contains_point_ntsc((s32)(player + 0xA0), v->stayRegion, NULL)) {
                v->target = *(vu0_q *)(player + 0xA0);
                break;
            }
        }
        if (!talking_character_line_is_pending(o)) func_L01_00591BD8((u8 *)o, 1, 1);
        break;
    }
    targetAngle = station_angle(o, v);
    angle_approach_accel_pal(&o->transform.angles[2], targetAngle, &v->angularVelocity,
                  0.0050265486f, 0.0050265486f, 0.18849558f, 0);
    moby_array[0][v->linkedIndex].transform.rotation = o->transform.rotation;
}
