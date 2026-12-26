#include "common.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x3C];
    u8 *moby;
} Target;

typedef struct {
    u8 pad0[0x18];
    u8 *last_attacker;
    u8 pad1C[8];
    s16 memory_timer;
} Hits;

extern Target D_0023EE80[];

extern void func_00541E10(u8 *, u8 *);
extern s32 gui_base_set_alpha(s16 *);
extern u8 *func_0053F490(u8 *, s32, s32);
extern s32 func_00492888(u8 *);
extern void func_00541BE8(u8 *, s32, s32, s32);

/* Reads the moby's pending hit and, when it comes from an attacker that passes func_00492888 and
   differs from the remembered one, remembers it for a while and returns the hit's damage;
   otherwise returns 0. */
f32 moby_take_new_hit(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    Hits *memory;
    u8 *hit;

    func_00541E10(moby, NULL);
    memory = (Hits *)(vars + 0x50);
    if (memory->last_attacker != NULL) {
        if (memory->last_attacker[0x20] == 0xFE) {
            goto clear;
        }
        if (memory->last_attacker[0x20] == 0xFD) {
            goto clear;
        }
    }
    if (gui_base_set_alpha((s16 *)(vars + 0x74)) != 0) {
    clear:
        memory->last_attacker = NULL;
    }
    if (moby[0x2C] == 0xFF || (&D_0023EE80[0] + moby[0x2C])->moby != moby) {
        hit = NULL;
    } else {
        hit = func_0053F490(moby, 0x0FFFFFFF, 0);
    }
    moby[0x2C] = 0xFF;
    if (hit != NULL && *(u8 **)(hit + 0x20) != NULL && func_00492888(*(u8 **)(hit + 0x20)) != 0 &&
        memory->last_attacker != *(u8 **)(hit + 0x20)) {
        memory->last_attacker = *(u8 **)(hit + 0x20);
        memory->memory_timer = 0x78;
        func_00541BE8(moby, 1, 0, 0);
        return *(f32 *)(hit + 0x2C);
    }
    return 0.0f;
}
