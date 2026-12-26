/* cflags: -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "pal/player_slots.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[8];
    f32 radius;
} Range;

typedef struct {
    u8 pad00[0x324];
    Range *range;
} PlayerObject;

typedef struct {
    u8 pad00[0xA0];
    vu0_q position;
    u8 padB0[0x25CC - 0xB0];
    s32 state;
    u8 pad25D0[0x2E20 - 0x25D0];
    f32 health;
    u8 pad2E24[0x2EF4 - 0x2E24];
    PlayerObject *object;
    u8 pad2EF8[0x2F10 - 0x2EF8];
    s32 index;
} Player;

/* The individual update and the final total refer to the same counter array. */
extern struct {
    u8 pad00[0x558];
    u16 nearby[PAL_PLAYER_SLOT_COUNT];
} D_L01_0038EAC0;
extern s32 func_00512748(u8 *);
extern s32 hero_vehicle_is_wrecked(Player *);
extern s32 hero_net_is_responsive(void *);

/* Count nearby players in two rings, filtering by height before the planar distance test. */
void hero_count_nearby(Player *hero) {
    PlayerObject *obj = hero->object;
    Player *p;
    f32 limit, radius, outer, inner, dist;
    vu0_q a, b, d;
    union {
        vu0_q q;
        f32 x;
    } sum;
    s32 i, id, enemy_near, allies_near;
    if (!obj)
        return;
    radius = obj->range->radius;
    limit = 3.f;
    outer = radius + limit;
    inner = radius + 1.f;
    outer *= outer;
    inner *= inner;
    enemy_near = 0;
    allies_near = 0;
    for (i = 0, p = (Player *)hero_pointers[0]; i < PAL_PLAYER_SLOT_COUNT; p = (Player *)hero_pointers[++i]) {
        if (!p || p == hero)
            continue;
        a = hero->position;
        b = p->position;
        if (__builtin_fabsf(vec_z(a) - vec_z(b)) > limit)
            continue;
        d = vu0_sub_xyz(a, b);
        sum.q = vu0_sum_xy(vu0_square(d));
        dist = vu0_read_x(sum.q);
        if (func_00512748((u8 *)p) != func_00512748((u8 *)hero)) {
            if (p->health <= 0.f || (id = p->state) == 0x39 || id == 0x68 || id == 0x6a || id == 0x76 ||
                id == 0x7a || id == 0x7b || id == 0x7e || id == 0x7f || id == 0x94 || id == 0x99 ||
                hero_vehicle_is_wrecked(p)) {
                if (hero_net_is_responsive(p) && dist < inner) {
                    D_L01_0038EAC0.nearby[hero->index]++;
                    enemy_near = 1;
                }
            }
        } else if (dist < outer)
            allies_near++;
    }
    if (enemy_near && allies_near > 0)
        D_L01_0038EAC0.nearby[hero->index] += allies_near;
}
