
#include "common.h"

typedef struct {
    char pad[8];
    s32 *f8;
    char pad2[0xC];
} Ent;

typedef struct {
    char pad[0x34];
    Ent *f34;
    char pad2[0x1C];
    s32 f54;
} Cfg;

typedef struct {
    char pad0[4];
    s32 f4;
    char pad1[0x13A8];
    u8 b13B0;
    u8 b13B1;
} Big;

extern Cfg D_31CCC4;
extern Big D_31B9B8;
s32 D_0021FC5C = 0;
s32 D_0021FC58 = 0;
extern s32 func_004D5608(void *);
extern s32 func_004E7000(s32 *, s32, s32);
extern void func_00497980(s32);

/* Entry selected by D_31CCC4.f54, or 0 when the index is negative. */
static inline Ent *func_004D6590_current(void)
{
    Cfg *cfg = &D_31CCC4;

    if (cfg->f54 < 0)
        return 0;
    return &cfg->f34[cfg->f54];
}

/* When accepted, buys or selects the highlighted shop entry and plays a sound that depends on
   its type and on whether the selection of that extra changes. */
void func_004D6590(s32 accepted)
{
    s32 *s0;
    s32 v;
    s32 prev;
    s32 cur;

    if (accepted == 0)
        return;

    s0 = func_004D6590_current()->f8;

    if (func_004D5608(s0) == 0) {
        D_31B9B8.b13B1 = 1;
        D_31B9B8.b13B0 = 1;
    }

    func_004E7000(s0, 0, 0);
    D_31B9B8.f4 |= 5;

    v = s0[0];
    if ((u32)(v - 0xA) < 2) {
        prev = (v == 0xB) ? D_0021FC5C : D_0021FC58;
        cur = s0[1];
        if (prev != cur) {
            if (s0[0] == 0xB)
                D_0021FC5C = cur;
            else if (s0[0] == 0xA)
                D_0021FC58 = cur;
            if (s0[2] > 0)
                func_00497980(0x21);
            else
                func_00497980(0x16);
        } else {
            func_00497980(4);
        }
    } else if (v == 8) {
        func_00497980(0x3A);
    } else if (v == 9) {
        func_00497980(0x39);
    }
}
