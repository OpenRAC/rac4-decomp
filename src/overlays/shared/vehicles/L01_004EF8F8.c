/* cflags: -mvu0-use-vf0-vf13 @divpad */
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad00[0x40];
    vu0_q *(*f40)(Moby *);
} Hook;

typedef struct {
    vu0_q row[4];
} Matrix;

typedef struct {
    u8 pad000[0x40];
    u8 f40;
    u8 pad041[0xB];
    Hook *f4C;
    u8 pad050[0x80];
    Moby *fD0[4];
    Matrix fE0[4];
    u8 pad1E0[0x110];
    Matrix f2F0[4];
} Vars;

struct Moby {
    u8 pad00[0x38];
    u64 f38;
    u8 pad40[0x27];
    u8 f67;
    u8 pad68[0x44];
    Vars *fAC;
    u8 padB0[8];
    Moby *fB8;
};

extern Moby *moby_array_end;

extern void func_0047B6A8(Moby *, s32, vu0_q, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32);
extern void func_0047B320(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern void func_0046C7D0(void *owner, void *entry);
extern void moby_delete(Moby *);
extern s32 moby_pool_release(void *object);

/* Stores a vector as a quadword. */
static __inline__ void store_quad(vu0_q *to, vu0_q v) {
    *to = vu0_to_quad(v);
}

/* Removes a shield and its four plates; with burst set they break into debris first. */
void func_L01_004EF8F8(Moby *moby, s32 burst) {
    Vars *vars = moby->fAC;
    vu0_q speed, first;
    s32 i;

    if (burst) {
        Hook *hook = vars->f4C;
        moby->f38 = moby->fB8->f38;
        store_quad(&first, vu0_resize_copy(*hook->f40(moby->fB8), 0.083333336f));
        speed = first;
        if (moby->fB8->f67 != 11 && vars->f40 == 0) {
            func_0047B6A8(moby, 0x3FF, first, 1, 0x23, -1.0f, 3.0f, 6.0f, 5.0f, 15.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0);
        } else {
            func_0047B320(moby, 0x3FF, first, 1.0f, 1.5f, 0.5f, 0.75f, 0xFF, 1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3, 0, 0);
        }
    }
    for (i = 0; i < 4; i++) {
        if (vars->fD0[i] != 0) {
            if (burst) {
                vars->fD0[i]->f38 = moby->fB8->f38;
                if (moby->fB8->f67 != 11 && vars->f40 == 0) {
                    func_0047B6A8(vars->fD0[i], 0x3FF, speed, 1, 0x23, -1.0f, 3.0f, 6.0f, 5.0f, 15.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0);
                } else {
                    func_0047B320(vars->fD0[i], 0x3FF, speed, 1.0f, 1.5f, 0.5f, 0.75f, 0xFF, 1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3, 0, 0);
                }
            }
            func_0046C7D0(vars->fD0[i], &vars->fE0[i]);
            func_0046C7D0(vars->fD0[i], &vars->f2F0[i]);
            moby_delete(vars->fD0[i]);
            vars->fD0[i] = 0;
        }
    }
    if (moby_array_end < moby) {
        moby_delete(moby);
    } else if (moby_pool_release(moby) == 0) {
        moby_delete(moby);
    }
}
