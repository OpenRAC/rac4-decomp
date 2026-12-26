#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct Obj Obj;

typedef struct Moby {
    u8 pad00[0x10];
    u128 f10;
    u8 pad20[0x10];
    u8 f30;
    u8 f31;
    u16 f32;
    u16 mode_flags;
    u16 f36;
    u8 pad38[0x36];
    s16 f6E;
    u8 pad70[0x3C];
    void *pvars;
} Moby;

typedef struct Target {
    u8 pad00[4];
    f32 f4;
    s32 f8;
} Target;

typedef struct Vars {
    u8 pad00[0x50];
    Target f50;
    u8 pad5C[4];
    Moby *f60;
} Vars;

extern void *moby_spawn_pal(s32 classId, s32 privateSize);
extern void moby_update_bounds(void *object);
extern void moby_set_state(Obj *obj, u8 mode, s32 arg);

// Spawns a class 0x2083 moby with this moby's quad at 0x10 and its 0x30/0x32 fields (0x31 set to 1), stores it at
// vars+0x60, sets vars+0x54 to 6.25 and bit 8 of vars+0x58, sets +0x6E to -1 and bit 0x10 of +0x36, then calls
// `moby_set_state`(moby, 1, -1).
void attached_child_spawn_class_2083(Moby *moby) {
    Vars *vars = moby->pvars;
    Moby *spawn;
    Target *target;

    spawn = moby_spawn_pal(0x2083, 0);
    if (spawn != NULL) {
        spawn->f10 = moby->f10;
        spawn->f32 = moby->f32;
        spawn->f30 = moby->f30;
        spawn->f31 = 1;
        spawn->mode_flags = (spawn->mode_flags & ~3) | 0x800;
        moby_update_bounds(spawn);
    }
    vars->f60 = spawn;
    target = &vars->f50;
    target->f4 = 6.25f;
    target->f8 |= 8;
    moby->f6E = -1;
    moby->f36 |= 0x10;
    moby_set_state((Obj *)moby, 1, -1);
}
