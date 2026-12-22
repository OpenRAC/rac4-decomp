#include "common.h"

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
extern void func_0046BDD0(u8 *);
extern void func_00473A88(u8 *, s32, s32);
extern s32 func_00453538(u16 *);
extern s32 func_L06_004BF438(void);
extern Hero *func_00510BE8(s32);
extern s32 func_0047BA40(Quadword, s32);
extern s32 func_0046B5B8(void **, Hero *, Row *);
extern void func_0051FDC0(void *, void *, void *, s32, s32, s32, s32, s32);

/* When exactly one player is in the region, move that player to a
 * recent position of the other player if still inside on the next update. */
void func_L06_004BF208(u8 *moby)
{
    enum { PLAYER_COUNT = 2 };
    Vars *v;
    s32 mask, i, inside, last;
    void *out;

    if (D_0021E694 != 0 || D_0021E698 != 1) {
        func_0046BDD0(moby);
        return;
    }
    v = *(Vars **)(moby + 0xAC);
    if (moby[0x20] == 0) {
        if (v->region == -1) {
            func_0046BDD0(moby);
            return;
        }
        v->busy = 0;
        v->timer = 0;
        func_00473A88(moby, 2, -1);
    }
    switch (moby[0x20]) {
    case 1:
        if (func_00453538(&v->timer))
            func_00473A88(moby, 2, -1);
        break;
    case 2:
        if (func_L06_004BF438())
            break;
        mask = 0;
        for (i = 0; i < PLAYER_COUNT; i++) {
            if (func_0047BA40(func_00510BE8(i)->position, v->region))
                mask |= 1 << i;
        }
        if (mask == 0 || mask == 3)
            break;
        inside = (mask ^ 1) & 1;
        last = PLAYER_COUNT - 1;
        v->from = func_00510BE8(inside);
        v->to = func_00510BE8(last - inside);
        func_00473A88(moby, 3, -1);
        break;
    case 3:
        if (func_L06_004BF438() || !func_0047BA40(v->from->position, v->region)) {
            func_00473A88(moby, 2, -1);
            break;
        }
        v->busy = 1;
        if (func_0046B5B8(&out, v->to, NULL)) {
            func_0051FDC0(v->from, out, (u8 *)out + 0x10, -1, 1, 1, 0, 1);
            v->timer = (s32)(v->seconds * 6e+01f);
            func_00473A88(moby, 1, -1);
        }
        v->busy = 0;
        break;
    }
}
