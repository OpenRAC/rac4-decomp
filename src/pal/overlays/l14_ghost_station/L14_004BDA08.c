/* cflags: @divpad -mvu0-use-vf0-vf3 -mno-split-addresses */
#include "common.h"
#include "vu0.h"
#include "names/pal/levels.h"

typedef struct Vars {
    s32 f0;
} Vars;
typedef struct Moby {
    char _p0[0xAC];
    Vars *fAC;
    char _pB0[0xE];
    u8 fBE;
    char _pBF;
    vu0_q fC0[3];
} Moby;

extern vu0_q D_002226D0;
extern f32 func_00472EB8(f32, f32);
extern void func_0046CAB8(Moby *, s32 *, s32 *);
extern void func_0047BC58(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
extern void func_L00_005F32B0(Moby *);
extern void moby_spawn_copy(Moby *, s32, s32);
extern void func_L14_0055CEE0(Moby *, s32);
extern s32 func_004E2EF0(s32, s32, Moby *);
extern void func_0046C6B0(Moby *);

// Destroys a moby that was hit: its burst, its pieces and its sound, then the moby itself. The speed that it works out for the pieces is not used.
void func_L14_004BDA08(Moby *moby) {
    if (moby->fBE & 4) {
        Vars *vars = moby->fAC;
        vu0_q velocity;
        s32 color, glow;

        velocity = vu0_resize_at(&moby->fC0[1], func_00472EB8(9.75f, 16.25f) * 0.020000001f);
        func_0046CAB8(moby, &color, &glow);
        func_0047BC58(moby, color, D_002226D0, 1.0f, 2.0f, 1.0f, 2.0f, 0xFF, 0xB4, 0, 0, 20.0f, -1.0f, 1.0f, 1.0f, 0x23, 0, 3, 0, 0);
        func_L00_005F32B0(moby);
        moby_spawn_copy(moby, 0x26AF, 0);
        if (vars->f0 != -1) {
            func_L14_0055CEE0(moby, vars->f0);
        }
        func_004E2EF0(0, 0, moby);
        func_0046C6B0(moby);
    }
}
