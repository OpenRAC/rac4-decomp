/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_41.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"


typedef struct {
    u8 pad0[0x12];
    s16 count;
    u8 pad14[0x20 - 0x14];
    s32 *list;
    u8 pad24[0x30 - 0x24];
} Group;

typedef struct {
    u8 pad0[0x20];
    Group groups[1];
} Paths;

typedef struct {
    u8 pad0[0x30];
    vu0_q pos;
    u8 pad40[0x40];
} Cuboid;

typedef struct {
    u8 pad0[0x20];
    s32 home[4];
} TeamIds;

typedef struct {
    u8 pad0[0x65C];
    TeamIds *ids;
} Score;

typedef struct {
    u8 pad0[0x38];
    s8 f38;
    s8 flag_manual_return;
} MatchRules;

typedef struct {
    u8 pad0[0x27B];
    u8 riding_vehicle;
} Camera;

typedef struct {
    u8 pad0[0xBC];
    s16 classId;
} Ground;

typedef struct Player {
    u8 pad0[0xA0];
    vu0_q pos;
    u8 padB0[0x2EC - 0xB0];
    Ground *ground;
    u8 pad2F0[0x3F0 - 0x2F0];
    s32 state_frames;
    u8 pad3F4[0x25CC - 0x3F4];
    s32 state;
    u8 pad25D0[0x2E20 - 0x25D0];
    f32 health;
    u8 pad2E24[0x2EE8 - 0x2E24];
    void *carried;
    u8 pad2EEC[0x2EF4 - 0x2EEC];
    s32 vehicle;
    u8 pad2EF8[4];
    Camera *camera;
    u8 pad2F00[0x2F10 - 0x2F00];
    u8 index;
    u8 pad2F11[3];
    s32 team;
} Player;

typedef struct {
    f32 pos[3];
    u8 padC[0x12 - 0xC];
    s16 carrier;
    s16 team;
    u8 placed;
    u8 pad17[5];
    s32 drop_time;
} PVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0xAC - 0x21];
    PVars *pvars;
    u8 padB0[0xBC - 0xB0];
    s16 classId;
} Moby;

extern Score match_player_stats;
extern MatchRules *match_rules;
extern Paths *level_areas;
extern Cuboid *level_cuboids;
typedef struct {
    u8 pad0[0x218];
    s32 time;
} Clock;

extern Clock online_session_state_pal;
extern s32 level_game_time_pal[];
extern Player *hero_list_full[10];
extern s32 rand_below_pal(s32);
extern s32 hero_vehicle_is_wrecked(void *);
extern s32 flag_event_pending_home(Moby *);
extern void flag_send_touch_event(Moby *, f32 *);
extern s32 flag_event_pending_return(Moby *);
extern s32 flag_event_pending_pickup(Moby *);
extern s32 flag_is_at_home(Moby *);
extern s32 flag_hits_solid_behind(Moby *);
extern void flag_event_send_return(Moby *, s32, u8);
extern void flag_event_send_pickup(Moby *, s32);

/* The low halves of two quadwords as one vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* The squared distance between two points, x, y and z lanes. */
static __inline__ f32 distance2(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum;

    sum = vu0_sum_slot_xyz(vu0_square(vu0_sub_xyz(a, b)), vu0_ones(), &saved[0]);
    saved[0] = sum;
    return vu0_read_x(sum);
}

typedef struct {
    u8 f;
} Flag;

static __inline__ s32 is_alive(Player *pl) {
    Flag r;
    r.f = 0;
    if (pl->camera != 0 && pl->camera->riding_vehicle != 0)
        r.f = pl->state == 0x31;
    return r.f;
}

static __inline__ s32 below(f32 a, f32 b) {
    s32 r = a < b;
    return (u8)r;
}

/* Whether the player is dead or in a state in which he cannot act. */
#define IS_OUT(pl)                                                                                \
    ((pl)->health <= 0.0f || (pl)->state == 0x39 || (pl)->state == 0x68 || (pl)->state == 0x6A    \
     || (pl)->state == 0x76 || (pl)->state == 0x7A || (pl)->state == 0x7B || (pl)->state == 0x7E  \
     || (pl)->state == 0x7F || (pl)->state == 0x94 || (pl)->state == 0x99 || func_00540958(pl))

/* When the flag is idle (state 1) and skip is 0, moves a flag with no home to a random point of
   its team's group, returns it 40 seconds after it was dropped, and lets a nearby player take it
   or, with the option set, a teammate send it home. Always returns 0. */
s32 flag_check_touch(Moby *moby, s32 skip) {
    PVars *vars = moby->pvars;

    if (skip == 0 && moby->state == 1) {
        if (match_rules->f38 != 0 && vars->placed == 0) {
            s32 id = -1;

            if (moby->classId == 0x1C2F)
                id = match_player_stats.ids->home[1];
            else if (moby->classId == 0x1C31)
                id = match_player_stats.ids->home[0];
            else if (moby->classId == 0x26BC)
                id = match_player_stats.ids->home[2];
            else if (moby->classId == 0x26BD)
                id = match_player_stats.ids->home[3];
            if (id != -1) {
                Group *group = &level_areas->groups[id];

                if (group != 0 && group->count > 0) {
                    Cuboid *cuboid = &level_cuboids[group->list[rand_below_pal(group->count)]];

                    if (!flag_event_pending_home(moby)) {
                        vu0_q pos = cuboid->pos;
                        f32 point[3];

                        point[0] = vec_x(pos);
                        point[1] = vec_y(pos);
                        point[2] = vec_z(pos);
                        flag_send_touch_event(moby, point);
                        vars->placed = 1;
                    }
                }
            }
        }
        if (!flag_event_pending_return(moby) && !flag_event_pending_pickup(moby)) {
            s32 can_touch = 1;

            if (level_game_time_pal[0] > vars->drop_time + 40000 && !flag_is_at_home(moby)) {
                flag_event_send_return(moby, 0, 0xFF);
                can_touch = 0;
            }
            if (!flag_hits_solid_behind(moby)) {
                flag_event_send_return(moby, 0, 0xFF);
                can_touch = 0;
            }
            if (can_touch) {
                Clock *game = &online_session_state_pal;
                s32 i;

                for (i = 0; i < 10; i++) {
                    Player *player = hero_list_full[i];

                    if (vars->drop_time + 3000 >= game->time && i == vars->carrier)
                        continue;
                    if (player == 0)
                        continue;
                    if (IS_OUT(player))
                        continue;
                    if (player->state == 0x99)
                        continue;
                    if (player->state_frames < 0x97)
                        continue;
                    if (player->vehicle != 0)
                        continue;
                    if (is_alive(player))
                        continue;
                    if (player->ground != 0 && player->ground->classId == 0x10C3)
                        continue;
                    if (below(distance2(moby->pos, player->pos), 4.0f)) {
                        if (player->team != vars->team && player->carried == 0) {
                            flag_event_send_pickup(moby, i);
                            player->carried = moby;
                            return 0;
                        }
                        if (match_rules->flag_manual_return != 0 && player->team == vars->team) {
                            if (0.1f < distance2(moby->pos, join(vu0_load_pair(vars->pos[0], vars->pos[1]),
                                                                 vu0_load_pair(vars->pos[2], 0)))) {
                                flag_event_send_return(moby, 0, player->index);
                                return 0;
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}
