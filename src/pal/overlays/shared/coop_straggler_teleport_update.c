#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_06.h"
#include "names/pal/levels.h"

typedef unsigned int Quadword __attribute__((mode(TI)));

typedef struct Hero {
    u8 pad00[0xA0];
    Quadword position;
} Hero;

typedef struct Row Row;

typedef struct {
    s32 region, seconds;
    u16 timer;
    u8 busy;
    u8 pad0B;
    Hero *from, *to;
} Vars;

extern s32 is_multiplayer, local_play_mode;
extern void moby_delete_pal(u8 *);
extern void func_00474368(u8 *, s32, s32);
extern s32 timer_tick_halfword(u16 *);
extern s32 coop_any_hero_unavailable_l06(void);
extern Hero *local_hero_get_pal(s32);
extern s32 area_contains_point(Quadword, s32);
extern s32 respawn_history_find(void **, Hero *, Row *);
extern void hero_teleport(void *, void *, void *, s32, s32, s32, s32, s32);

/* When exactly one player is in the region, move that player to a
 * recent position of the other player if still inside on the next update. */
void coop_straggler_teleport_update(u8 *moby)
{
    enum { PLAYER_COUNT = 2 };
    Vars *v;
    s32 mask, i, inside, last;
    void *out;

    if (is_multiplayer != 0 || local_play_mode != 1) {
        moby_delete_pal(moby);
        return;
    }
    v = *(Vars **)(moby + 0xAC);
    if (moby[0x20] == 0) {
        if (v->region == -1) {
            moby_delete_pal(moby);
            return;
        }
        v->busy = 0;
        v->timer = 0;
        func_00474368(moby, 2, -1);
    }
    switch (moby[0x20]) {
    case 1:
        if (timer_tick_halfword(&v->timer))
            func_00474368(moby, 2, -1);
        break;
    case 2:
        if (coop_any_hero_unavailable_l06())
            break;
        mask = 0;
        for (i = 0; i < PLAYER_COUNT; i++) {
            if (area_contains_point(local_hero_get_pal(i)->position, v->region))
                mask |= 1 << i;
        }
        if (mask == 0 || mask == 3)
            break;
        inside = (mask ^ 1) & 1;
        last = PLAYER_COUNT - 1;
        v->from = local_hero_get_pal(inside);
        v->to = local_hero_get_pal(last - inside);
        func_00474368(moby, 3, -1);
        break;
    case 3:
        if (coop_any_hero_unavailable_l06() || !area_contains_point(v->from->position, v->region)) {
            func_00474368(moby, 2, -1);
            break;
        }
        v->busy = 1;
        if (respawn_history_find(&out, v->to, NULL)) {
            hero_teleport(v->from, out, (u8 *)out + 0x10, -1, 1, 1, 0, 1);
            v->timer = (s32)(v->seconds * 50.0f);
            func_00474368(moby, 1, -1);
        }
        v->busy = 0;
        break;
    }
}
