#include "common.h"
#include "names/level_00.h"

extern s32 func_00765A40(s32);
extern s32 func_L00_005C9F50(s32);
extern s32 func_L00_0077C668(s32);
extern u8 *mp_session;

typedef struct S2 { u8 pad[0xE8]; void (*fE8)(void *, s32); } S2;
typedef struct S1 { u8 pad[0x58]; S2 *f58; } S1;
typedef struct S0 { u8 pad[0x100]; S1 *f100; } S0;

// Show menu text 0xF79, then 0xF7A or 0xF7B depending on func_00765A40's result.
s32 func_L00_00730B60(S0 *menu) {
    S2 *t;
    s32 succeeded;
    func_L00_0077C668(*(s32 *)(mp_session + 0x68));
    t = menu->f100->f58;
    t->fE8(menu->f100, func_L00_005C9F50(0xF79));
    succeeded = func_00765A40(*(s32 *)(mp_session + 0x34));
    if (succeeded != 0) {
        t = menu->f100->f58;
        t->fE8(menu->f100, func_L00_005C9F50(0xF7A));
    } else {
        t = menu->f100->f58;
        t->fE8(menu->f100, func_L00_005C9F50(0xF7B));
    }
    return succeeded;
}
