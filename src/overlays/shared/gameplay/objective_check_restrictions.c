#include "common.h"
#include "object_record_lookup.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef f32 (*ObjectValueCallback)(void *object);
typedef s32 (*ObjectReadyCallback)(void *object);

typedef struct {
    ObjectValueCallback value;
    ObjectReadyCallback ready;
} ObjectQueryCallbacks;

typedef struct {
    ObjectValueCallback get_progress;
} ObjectProgressMethods;

typedef struct {
    u8 pad00[0xC];
    void *actor;
    const ObjectProgressMethods *methods;
} ObjectProgressState;

f32 node_control_get_progress(void *object);
s32 func_L01_004D1040(void *object);

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x8B];
    u8 *vars;
    u8 padB0[12];
    s16 id;
    u8 padBE[0x42];
} Object;

typedef struct {
    u8 pad0[0x88];
    u8 *(*get)(Object *);
} Hooks;

typedef struct {
    s32 total, pad4[3], other;
    u8 pad14[0xA0];
    s32 types[20];
    u8 pad104[0x114];
    s32 groups[9];
    u8 pad23C[0x64];
} Stats;

typedef struct {
    u8 pad0[0x5C];
    u16 hit1, pad5E, hit2, pad62, miss1, pad66, miss2;
} Accuracy;

typedef struct {
    u8 pad0[8];
    f32 start_health[2];
    u8 pad10[0x24];
    s32 time_limit_seconds;
    u8 min_accuracy_percent, only_weapon, banned_weapon, difficulty;
    u8 require_no_damage, track, total, other, ban_all_groups, require_squad_alive, only_group;
    u8 pad43[5];
    s32 min_seconds_left, target_index;
    u8 pad50[0x40];
    f32 min_actor_health;
    u8 *actor;
    u8 failed, target_done;
} State;

extern Object *moby_array, *moby_array_end;
extern s32 multiplayer_match_mode, coop_campaign_active, game_difficulty, game_frame_count;
extern Stats objective_start_stats[2], hero_stats[2];
extern Accuracy mission_accuracy_stats;
extern u8 *local_hero_get(s32);
typedef struct { u8 pad0[0x1D0]; Object *units[4]; } Squad;
extern Squad *squad_get(void);
extern s32 moby_is_dead_or_excluded(void *);

/* Returns a player's current counter for one weapon type (probably). */
static inline s32 liveType(s32 player, s32 id) {
    return hero_stats[player].types[id];
}

/* Returns a player's current counter for one group. */
static inline s32 liveGroup(s32 player, s32 id) {
    return hero_stats[player].groups[id];
}

/* Returns a player's current total counter. */
static inline s32 liveTotal(s32 player) {
    return hero_stats[player].total;
}

/* Returns a player's current second total counter. */
static inline s32 liveOther(s32 player) {
    return hero_stats[player].other;
}

/* Returns the moby at an index of the moby array. */
static inline Object *objectAt(s32 slot) {
    return (Object *)((u8 *)moby_array + (slot << 8));
}

/* Checks an objective's restrictions against the players' statistics since the snapshot (health
   lost, weapons and groups used, squad alive, time, accuracy, difficulty). Returns 1 when its
   target moby has just been finished with all of them met; a broken restriction marks it failed
   for good. */
s32 objective_check_restrictions(Object *moby)
{
    State *vars = (State *)moby->vars;

    if (vars->failed) return 0;
    if (vars->require_no_damage && (*(f32 *)(local_hero_get(0) + 0x2E20) < vars->start_health[0] ||
                     *(f32 *)(local_hero_get(1) + 0x2E20) < vars->start_health[1])) {
        vars->failed = 1;
        return 0;
    }
    if (*(u16 *)&vars->require_no_damage) {
        if (vars->actor) {
            if (*(f32 *)(vars->actor + 0x2E8) < vars->min_actor_health) {
                vars->failed = 1;
                return 0;
            }
        } else {
            Object *obj;
            for (obj = moby_array; obj < moby_array_end; ++obj) {
                Hooks *hooks = class_vtable_get(obj->id, 6, 0xD0);
                if (hooks && hooks->get && hooks->get(obj) && *(void **)(hooks->get(obj) + 0x2B8)) {
                    vars->actor = hooks->get(obj);
                }
            }
        }
    }
    if (vars->total && (objective_start_stats[0].total != liveTotal(0) ||
                     objective_start_stats[1].total != liveTotal(1))) {
        vars->failed = 1;
        return 0;
    }
    if (vars->other && (objective_start_stats[0].other != liveOther(0) ||
                     objective_start_stats[1].other != liveOther(1))) {
        vars->failed = 1;
        return 0;
    }
    if (vars->only_weapon) {
        s32 i;
        for (i = 0; i < 20; ++i) {
            if (i != vars->only_weapon && (objective_start_stats[0].types[i] != liveType(0, i) ||
                                 objective_start_stats[1].types[i] != liveType(1, i))) {
                vars->failed = 1;
                return 0;
            }
        }
    }
    if (vars->banned_weapon && (objective_start_stats[0].types[vars->banned_weapon] != liveType(0, vars->banned_weapon) ||
                       objective_start_stats[1].types[vars->banned_weapon] != liveType(1, vars->banned_weapon))) {
        vars->failed = 1;
        return 0;
    }
    if (vars->ban_all_groups) {
        s32 i;
        for (i = 0; i < 9; ++i) {
            if (objective_start_stats[0].groups[i] != liveGroup(0, i) ||
                objective_start_stats[1].groups[i] != liveGroup(1, i)) {
                vars->failed = 1;
                return 0;
            }
        }
    }
    if (vars->require_squad_alive) {
        s32 i;
        if (!multiplayer_match_mode && coop_campaign_active == 1) return 1;
        for (i = 0; i < 4; ++i) {
            Object *unit = squad_get()->units[i];
            if (unit && *(f32 *)(unit->vars + 0x50) <= 0.0f) {
                vars->failed = 1;
                return 0;
            }
        }
    }
    if (vars->only_group) {
        s32 i;
        for (i = 0; i < 9; ++i) {
            if (i != vars->only_group && (objective_start_stats[0].groups[i] != liveGroup(0, i) ||
                                  objective_start_stats[1].groups[i] != liveGroup(1, i))) {
                vars->failed = 1;
                return 0;
            }
        }
    }
    if (vars->target_index != -1) {
        if (moby_is_dead_or_excluded(objectAt(vars->target_index))) {
            vars->target_done = 1;
        } else if (moby_array[vars->target_index].id == 0x20B5 && moby_array[vars->target_index].state == 3) {
            vars->target_done = 1;
        } else if (moby_array[vars->target_index].id == 0x2745 && moby_array[vars->target_index].state == 2) {
            vars->target_done = 1;
        }
    }
    if (!vars->target_done) return 0;
    vars->target_done = 0;
    if (vars->time_limit_seconds && (s32)(vars->time_limit_seconds * 60.0f) < game_frame_count) return 0;
    if (vars->min_accuracy_percent) {
        s32 hits = mission_accuracy_stats.hit1 + mission_accuracy_stats.hit2;
        if ((f32)hits / (hits + mission_accuracy_stats.miss1 + mission_accuracy_stats.miss2) < vars->min_accuracy_percent * 0.01f) return 0;
    }
    if (vars->difficulty != 5 && vars->difficulty != game_difficulty) return 0;
    if (vars->min_seconds_left) {
        Object *obj;
        for (obj = moby_array; obj < moby_array_end; ++obj) {
            if (obj->id == 0x2116 && *(s16 *)(obj->vars + 0x84) < (s32)(vars->min_seconds_left * 60.0f)) return 0;
        }
    }
    if (vars->only_weapon && objective_start_stats[0].types[vars->only_weapon] == liveType(0, vars->only_weapon) &&
        objective_start_stats[1].types[vars->only_weapon] == liveType(1, vars->only_weapon)) return 0;
    /* The snapshot uses type here, while the live counters use group. */
    if (vars->only_group && objective_start_stats[0].groups[vars->only_weapon] == liveGroup(0, vars->only_group) &&
        objective_start_stats[1].groups[vars->only_weapon] == liveGroup(1, vars->only_group)) return 0;
    return 1;
}
