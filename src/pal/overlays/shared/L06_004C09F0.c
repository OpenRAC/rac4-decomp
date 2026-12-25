#include "common.h"
#include "names/pal/game.h"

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

extern s32 D_0021E714, D_0021E718;
extern void func_0046C6B0(u8 *);
extern void func_00474368(u8 *, s32, s32);
extern s32 func_00453D50(u16 *);
extern s32 func_L06_004C0C20(void);
extern Hero *func_00511CC0(s32);
extern s32 area_contains_point(Quadword, s32);
extern s32 func_0046BE78(void **, Hero *, Row *);
extern void hero_teleport(void *, void *, void *, s32, s32, s32, s32, s32);

/* When exactly one player is in the region, move that player to a
 * recent position of the other player if still inside on the next update. */
void func_L06_004C09F0(u8 *moby)
{
    enum { PLAYER_COUNT = 2 };
    Vars *v;
    s32 mask, i, inside, last;
    void *out;

    if (D_0021E714 != 0 || D_0021E718 != 1) {
        func_0046C6B0(moby);
        return;
    }
    v = *(Vars **)(moby + 0xAC);
    if (moby[0x20] == 0) {
        if (v->region == -1) {
            func_0046C6B0(moby);
            return;
        }
        v->busy = 0;
        v->timer = 0;
        func_00474368(moby, 2, -1);
    }
    switch (moby[0x20]) {
    case 1:
        if (func_00453D50(&v->timer))
            func_00474368(moby, 2, -1);
        break;
    case 2:
        if (func_L06_004C0C20())
            break;
        mask = 0;
        for (i = 0; i < PLAYER_COUNT; i++) {
            if (area_contains_point(func_00511CC0(i)->position, v->region))
                mask |= 1 << i;
        }
        if (mask == 0 || mask == 3)
            break;
        inside = (mask ^ 1) & 1;
        last = PLAYER_COUNT - 1;
        v->from = func_00511CC0(inside);
        v->to = func_00511CC0(last - inside);
        func_00474368(moby, 3, -1);
        break;
    case 3:
        if (func_L06_004C0C20() || !area_contains_point(v->from->position, v->region)) {
            func_00474368(moby, 2, -1);
            break;
        }
        v->busy = 1;
        if (func_0046BE78(&out, v->to, NULL)) {
            hero_teleport(v->from, out, (u8 *)out + 0x10, -1, 1, 1, 0, 1);
            v->timer = (s32)(v->seconds * 50.0f);
            func_00474368(moby, 1, -1);
        }
        v->busy = 0;
        break;
    }
}
