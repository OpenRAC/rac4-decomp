#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0xA0];
    u128 qA0;
    u8 padB0[0x251C];
    s32 f25CC;
    u8 pad25D0[0x850];
    f32 f2E20;
} Type1;

typedef struct {
    u8 pad0[0x10];
    u128 q10;
} Type2;

typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x9B];
    s16 fBC;
} Type3;

typedef struct {
    u8 pad0[0x18];
    Type3 *f18;
} Type4;

extern Type4 D_00242440;

extern void *local_hero_get(s32 arg0);
extern s32 hero_vehicle_is_wrecked(void *object);
extern void player_mobys_restore_collision_except(s32 owner_id);
extern s32 coll_test_line(u128 *, void *, s32, s32, s32);
extern void moby_set_state(void *o, u8 state, s32 type);
extern void player_mobys_clear_collision(void);

/* Whether moby m is in state */
static inline s32 func_L01_00510860_in_state(Type3 *m, s32 state)
{
    return m->f20 == state;
}

/* A targetable moby in state 3 is set to state 4 */
static inline void func_L01_00510860_wake(u8 targetable)
{
    if (targetable && func_L01_00510860_in_state(D_00242440.f18, 3)) {
        moby_set_state(D_00242440.f18, 4, -1);
    }
}

/* Casts a ray from `from` to `to` ignoring obj; a ray stopped by a targetable moby in state 3 sets it to state 4 */
static inline s32 func_L01_00510860_trace(u128 *from, u128 *to, Type2 *obj)
{
    s32 hit;
    s32 found;
    Type3 *m;

    player_mobys_restore_collision_except(-1);
    hit = coll_test_line(from, to, 0, (s32)obj, 0);
    if (hit != 0) {
        found = 0;
        m = D_00242440.f18;
        if (m != 0 && m->f20 != 0xFE && m->f20 != 0xFD && (m->fBC == 0x186D || m->fBC == 0x10A9)) {
            found = 1;
        }
        func_L01_00510860_wake(found);
    }
    player_mobys_clear_collision();
    return hit;
}

/* Traces from the turret to a hero, moving a hit breakable in state 3 to state 4. Returns 0 when
   the trace hits a turret or boss moby (class 0x2689 or 0x2510), and 1 otherwise, also without
   tracing when the hero is down or in certain states. */
s32 station_turret_line_of_fire_clear(Type2 *obj, s32 index)
{
    u128 from;
    u128 to;
    Type1 *hero;
    s32 hit;
    Type3 *m;

    from = obj->q10;
    hero = local_hero_get(index);
    if (hero->f2E20 <= 0.0f) {
        return 1;
    }
    if (hero->f25CC == 0x39 || hero->f25CC == 0x68 || hero->f25CC == 0x6A || hero->f25CC == 0x76
        || hero->f25CC == 0x7A || hero->f25CC == 0x7B || hero->f25CC == 0x7E || hero->f25CC == 0x7F
        || hero->f25CC == 0x94 || hero->f25CC == 0x99) {
        return 1;
    }
    if (hero_vehicle_is_wrecked(hero) != 0) {
        return 1;
    }
    to = hero->qA0;
    hit = func_L01_00510860_trace(&from, &to, obj);
    if (hit != 0) {
        m = D_00242440.f18;
        if (m != 0 && (m->fBC == 0x2689 || m->fBC == 0x2510)) {
            return 0;
        }
    }
    return 1;
}
