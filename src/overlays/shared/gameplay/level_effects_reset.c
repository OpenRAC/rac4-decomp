#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 b0;
    u8 b1;
    u8 pad2[0x3E];
    s32 f40;
    u8 pad44[0xC];
} Slot;
typedef struct {
    s32 f0;
    s32 f4;
    s32 pad[2];
} Link;
typedef struct {
    u8 pad[0x1C];
    s32 f1C;
} Gravity;
typedef struct {
    s32 v[4];
} Row;
typedef struct {
    u8 pad0[8];
    s16 f8;
    s16 fA;
    u8 padC[0xAC];
    u8 *list[4];
} Table;

extern Slot D_003324E0[];
extern Link D_003353C8[];
extern Gravity D_003338E0[];
extern s32 D_003359D8[];
extern s32 D_003355C8[];
extern Row D_00335320[];
extern Table screen_effect_state;
s32 D_0022014C = 0;
extern s32 is_multiplayer;
extern s32 D_00222F58;
extern s32 D_00222F5C;
extern s32 D_00222F60;

extern s32 nav_graph_reset_node_flags(void);
extern void (**class_vtable_get(s32, s32, s32))(void);
extern u8 *func_00414F48(vu0_q *, s32);
extern void mobys_collect_class_135f(void);

/* Clears the level's effect pools, runs the class handlers and spawns the four table objects. */
void level_effects_reset(void) {
    s32 i, j, k, m, next;
    void (**handler)(void);
    u8 *moby;
    vu0_q v;

    nav_graph_reset_node_flags();
    D_0022014C = 0;
    for (k = 0; k < 64; k++) {
        Slot *slot = D_003324E0 + k;
        slot->b1 = 0;
        slot->f40 = 0;
    }
    for (k = 31; k >= 0; k--) D_003353C8[k].f4 = 0;
    for (k = 127; k >= 0; k--) D_003338E0[k].f1C = 0;
    m = -1;
    for (k = 63; k >= 0; k--) D_003359D8[k] = m;
    D_003359D8[64] = 0;
    D_003355C8[0x100] = 0;
    D_00222F58 = 0;
    screen_effect_state.f8 = -1;
    screen_effect_state.fA = -1;
    for (k = 0; k < 10; k = next) {
        next = k + 1;
        for (j = 0; j < 4; j++) D_00335320[k].v[j] = 0;
    }
    if (is_multiplayer == 0) {
        handler = class_vtable_get(0x263B, 0, 0xC);
        if (handler && *handler) (*handler)();
    }
    if (is_multiplayer == 1) {
        handler = class_vtable_get(0x265B, 0, 0x14);
        if (handler && *handler) (*handler)();
    }
    v = vu0_pack(vu0_pair_const(0x40A00000, 0x40A00000), vu0_pair_const(0x40A00000, 0x3F800000));
    for (i = 0; i < 4; i++) {
        moby = func_00414F48(&v, 0);
        screen_effect_state.list[i] = moby;
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) |= 2;
    }
    D_00222F5C = 0;
    D_00222F60 = 0;
    mobys_collect_class_135f();
}
