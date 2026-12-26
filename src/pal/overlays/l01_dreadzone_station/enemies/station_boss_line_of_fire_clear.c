#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct Object Object;
typedef struct {
    u8 pad0[0x320];
    Object *target;
} Data;

struct Object {
    u8 pad0[0x10];
    u128 position;
    u8 pad20[0x8C];
    Data *data;
};

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x9B];
    s16 class_id;
} Moby;

typedef struct {
    u8 pad0[0x18];
    Moby *hit_moby;
} SightTraceResult;

extern SightTraceResult D_L01_00242440;

extern void player_mobys_restore_collision_except(s32 owner_id);
extern s32 coll_test_line(u128 *, u128 *, s32, void *, s32);
extern void moby_set_state(void *o, s32 state, s32 type);
extern void player_mobys_clear_collision(void);

static inline s32 func_L01_0050DA28_in_state(Moby *m, s32 state)
{
    return m->state == state;
}

static inline void func_L01_0050DA28_wake(u8 targetable)
{
    if (targetable && func_L01_0050DA28_in_state(D_L01_00242440.hit_moby, 3)) {
        moby_set_state(D_L01_00242440.hit_moby, 4, -1);
    }
}

static inline s32 func_L01_0050DA28_trace(u128 *from, u128 *to, Object *obj)
{
    s32 hit;
    s32 found;
    Moby *m;

    player_mobys_restore_collision_except(-1);
    hit = coll_test_line(from, to, 0, obj, 0);
    if (hit != 0) {
        found = 0;
        m = D_L01_00242440.hit_moby;
        if (m != 0 && m->state != 0xFE && m->state != 0xFD && (m->class_id == 0x186D || m->class_id == 0x10A9)) {
            found = 1;
        }
        func_L01_0050DA28_wake(found);
    }
    player_mobys_clear_collision();
    return hit;
}

/* Traces from the boss to its stored target, moving a hit breakable of class 0x186D or 0x10A9 in
   state 3 to state 4. Returns 0 when the trace hits a class 0x2689 or 0x2510 moby, else 1. */
s32 station_boss_line_of_fire_clear(Object *moby)
{
    u128 from;
    u128 to;
    Object *target;
    Object **target_slot;
    s32 hit;
    Moby *m;

    from = moby->position;
    target_slot = &moby->data->target;
    target = *target_slot;
    if (!target) {
        return 1;
    }
    to = target->position;
    hit = func_L01_0050DA28_trace(&from, &to, moby);
    if (hit != 0) {
        m = D_L01_00242440.hit_moby;
        if (m != 0 && (m->class_id == 0x2689 || m->class_id == 0x2510)) {
            return 0;
        }
    }
    return 1;
}
