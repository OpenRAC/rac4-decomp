#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    s32 flags;
    s32 pad4;
    s32 owner;
} Buffer;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    void *vars;
    u8 padB0[0x48];
    f32 fF8;
} Obj;

typedef struct {
    s32 f0;
    u8 pad4[0x14];
    f32 f18;
} Vars;

typedef struct { u8 f; } Flag;

extern s32 *D_00220710[1];
extern void func_0053CB20(void *, void *, s32);
extern void func_L41_00448CA0(void *);
extern void moby_update_bounds(void *);

static __inline__ s32 is_own(Buffer *b) {
    Flag r;

    r.f = 0;
    if (b != 0) {
        r.f = b->owner == *D_00220710[0];
    }
    return r.f;
}


/* Sets an object up from a received message. */
void func_L41_00449128(Obj *moby, Buffer *message) {
    Vars *vars = moby->vars;

    if (is_own(message)) {
        if ((message->flags & 0xF) == 0) {
            f32 place[3];
            f32 size;
            s32 owner;
            f32 height, y;
            vu0_q xy;

            func_0053CB20(message, place, 0xC);
            func_0053CB20(message, &size, 4);
            func_0053CB20(message, &owner, 4);
            func_0053CB20(message, &height, 4);
            func_L41_00448CA0(moby);
            y = place[1];
            xy = vu0_pair_mixed(place[0], y);
            moby->position = vu0_join(xy, vu0_z_and_zero(place[2]));
            moby->fF8 = size;
            vars->f0 = owner;
            vars->f18 = height;
            moby_update_bounds(moby);
        }
    }
}
