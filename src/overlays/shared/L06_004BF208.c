#include "common.h"
#include "names/game.h"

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

extern s32 D_0021E694, D_0021E698;
extern void moby_delete(u8 *);
extern void moby_set_state(u8 *, s32, s32);
extern s32 func_00453538(u16 *);
extern s32 func_L06_004BF438(void);
extern Hero *local_hero_get(s32);
extern s32 area_contains_point(Quadword, s32);
extern s32 func_0046B5B8(void **, Hero *, Row *);
extern void hero_teleport(void *, void *, void *, s32, s32, s32, s32, s32);

/* When exactly one player is in the region, move that player to a
 * recent position of the other player if still inside on the next update. */
void func_L06_004BF208(u8 *moby)
{
    enum { PLAYER_COUNT = 2 };
    Vars *v;
    s32 mask, i, inside, last;
    void *out;

    if (D_0021E694 != 0 || D_0021E698 != 1) {
        moby_delete(moby);
        return;
    }
    v = *(Vars **)(moby + 0xAC);
    if (moby[0x20] == 0) {
        if (v->region == -1) {
            moby_delete(moby);
            return;
        }
        v->busy = 0;
        v->timer = 0;
        moby_set_state(moby, 2, -1);
    }
    switch (moby[0x20]) {
    case 1:
        if (func_00453538(&v->timer))
            moby_set_state(moby, 2, -1);
        break;
    case 2:
        if (func_L06_004BF438())
            break;
        mask = 0;
        for (i = 0; i < PLAYER_COUNT; i++) {
            if (area_contains_point(local_hero_get(i)->position, v->region))
                mask |= 1 << i;
        }
        if (mask == 0 || mask == 3)
            break;
        inside = (mask ^ 1) & 1;
        last = PLAYER_COUNT - 1;
        v->from = local_hero_get(inside);
        v->to = local_hero_get(last - inside);
        moby_set_state(moby, 3, -1);
        break;
    case 3:
        if (func_L06_004BF438() || !area_contains_point(v->from->position, v->region)) {
            moby_set_state(moby, 2, -1);
            break;
        }
        v->busy = 1;
        if (func_0046B5B8(&out, v->to, NULL)) {
            hero_teleport(v->from, out, (u8 *)out + 0x10, -1, 1, 1, 0, 1);
            v->timer = (s32)(v->seconds * 6e+01f);
            moby_set_state(moby, 1, -1);
        }
        v->busy = 0;
        break;
    }
}
