/* Not matching yet: BYTES 8/432 (3 words differ) (tools/try_func.py func_L01_004C09C0 --diff). Not part of the build. */
/* cflags: -ffast-math */

#include "common.h"
#include "vu0.h"

typedef int quad __attribute__((mode(TI)));

typedef union {
    s32 word;
    s16 half[2];
} Parts;

typedef struct {
    u8 pad0[0x2C8];
    f32 floor;
    u8 pad2CC[0x68];
    s32 f334;
    s32 f338;
    s32 f33C;
    u8 pad340[0x158];
    f32 speed;
    Parts parts;
    u8 pad4A0[0x1D];
    u8 shown;
    u8 pad4BE[0x1F];
    u8 rare;
    u8 pad4DE[2];
    quad home;
} Vars;

typedef struct {
    u8 pad0[0x10];
    quad position;
    u8 pad20[0x54];
    s16 mask;
    u8 pad76[0x36];
    Vars *vars;
} Moby;

extern f32 D_00222BFC;
extern void func_L01_005A8A28(Moby *);
extern s32 func_L01_005B4FE8(Moby *, s32, s32);
extern s32 func_00472590(s32, s32);
extern f32 func_004725D8(f32, f32);

static __inline__ f32 lesser(f32 a, f32 b) {
    return a < b ? a : b;
}

static __inline__ f32 below(f32 z, f32 drop, f32 limit) { return fmin_asm(z - drop, limit); }
static __inline__ f32 below2(f32 z, f32 drop, f32 limit) { z -= drop; z = fmin_asm(z, limit); return z; }
static __inline__ f32 below3(f32 z, f32 limit) { f32 r = z - 10.0f; return limit < r ? limit : r; }
static __inline__ void put(f32 *p, f32 v) { *p = v; }
/* Sets up an object: remembers its place, picks its parts, speed and one of its two variants at random, and shows only the
 * part that belongs to the variant. */
void func_L01_004C09C0(Moby *moby) {
    Vars *vars = moby->vars;
    s32 i, wait, mask;

    vars->home = moby->position;
    func_L01_005A8A28(moby);
    vars->f33C = 3;
    vars->f334 = 0;
    i = func_00472590(0, 4);
    vars->parts.word = (1 << i) | (1 << (func_00472590(0, 3) + 16));
    if (func_004725D8(0.0f, 1.0f) < 0.1f) {
        vars->parts.word = vars->parts.half[1] << 16;
    }
    mask = vars->parts.half[0] | (vars->parts.half[1] << 5);
    moby->mask = mask;
    vars->rare = func_004725D8(0.0f, 1.0f) < 0.1f;
    for (wait = 0; wait < 6; wait++) {
    }
    vars->shown = func_00472590(1, 2);
    vars->speed = func_004725D8(1.7f, 2.3f);
    vars->floor = below3(((f32 *)&moby->position)[2], vu0_load_f(&D_00222BFC));
    for (i = 1; i < 4; i++) {
        func_L01_005B4FE8(moby, i, vars->shown == i);
    }
}
