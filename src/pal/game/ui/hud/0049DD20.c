#include "common.h"
#include "names/pal/game.h"

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    u8 pad24[0x10];
    u8 f34;
    u8 pad35[3];
    f32 f38;
} Type1;

typedef struct {
    Type1 e[8];
    u8 pad[0x20];
} Type2;

extern Type1 D_003070FC[];
extern Type2 D_003072A8__pal[];

extern s32 gui_context_current(void);
extern s32 gui_context_select(s32 a);

// Retarget the slot of a player's table: from its current blended position when it is active,
// otherwise jump straight to the target.
void func_0049DD20(s32 player, s32 index, f32 x, f32 y, f32 z, f32 w) {
    s32 saved;
    Type1 *e;
    Type2 *row;
    f32 t;
    saved = gui_context_current();
    gui_context_select(player);
    if (player == 4) {
        e = &D_003070FC[index];
    } else {
        row = &D_003072A8__pal[player];
        e = &row->e[index];
    }
    if (e->f34 != 0 || e->f38 != 0.0f) {
        t = e->f0;
        e->f14 += e->f4 * t;
        e->f18 += e->f8 * t;
        e->f1C += e->fC * t;
        e->f20 += e->f10 * t;
        e->f0 = 0.0f;
        e->f4 = x - e->f14;
        e->f8 = y - e->f18;
        e->fC = z - e->f1C;
        e->f10 = w - e->f20;
    } else {
        e->f0 = 1.0f;
        e->f18 = y;
        e->f1C = z;
        e->f20 = w;
        e->f4 = 0.0f;
        e->f8 = 0.0f;
        e->fC = 0.0f;
        e->f10 = 0.0f;
        e->f14 = x;
    }
    gui_context_select(saved);
}
