/* cflags: -O2 -G8 -mno-split-addresses */
#include "common.h"
#include "names/level_05.h"
#include "names/levels.h"

typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x10];
    u128 position;
} Sub450_4F2288;

typedef struct {
    u8 pad0[0x440];
    u128 f440;
} Sub470_4F2288;

typedef struct {
    u8 pad0[0x280];
    f32 health;
    s32 f284;
    u8 pad288[0x10];
    s32 f298;
    u8 pad29C[0x3A0 - 0x29C];
    u32 f3A0;
    u8 pad3A4[0x440 - 0x3A4];
    u128 position;
    Sub450_4F2288 *f450;
    u8 pad454[0x470 - 0x454];
    Sub470_4F2288 *f470;
    u8 pad474[9];
    u8 is_following;
} FlyingRiderVars;

typedef struct {
    u8 pad0[0xAC];
    FlyingRiderVars *vars;
} Moby;

extern u128 zero_vector;

s32 flying_rider_is_destroyed(Moby *);
f32 func_0058BD30(Moby *);
void func_0056A370(Moby *, s32, s32, u128, f32);
void func_00584A60(Moby *);
void func_0056D8F8(Moby *, s32);
void func_005FD330(s32, s32, Moby *, s32);
s32 func_003CB308(
    u128, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32,
    s32, s32, s32, s32, s32, s32, s32, s32,
    s32, s32, s32, s32, s32, s32, s32, s32,
    s32, s32, s32, s32, u128
);
void flying_rider_destroy(Moby *);
void func_0057F180(Moby *, s32, s32);
s32 func_005786C0(Moby *);
u128 func_0056BA20(u128, u128, f32);

/* Per-frame update of the object that owns moby class 0x2125: at zero health it explodes and is
   hidden, otherwise it animates and follows the position of a second linked object, blending
   once it has one. */
void func_L05_004F2288(Moby *moby) {
    FlyingRiderVars *vars;
    if (flying_rider_is_destroyed(moby) != 0) {
        return;
    }
    vars = moby->vars;
    if (func_0058BD30(moby) == 0.0f) {
        func_0056A370(moby, vars->f298, 0x800, 0, (f32)vars->f284);
    }
    func_00584A60(moby);
    func_0056D8F8(moby, 0);
    {
        u64 flags = vars->f3A0;
        if (flags == 0x10001) {
            func_005FD330(1, 0, moby, 0x2125);
        }
    }
    if (vars->health <= 0.0f) {
        func_003CB308(
            vars->f450->position, 0, 0x19, 0x14, 1.0f, 0.0f, 0.0f, 2.0f,
            0x14, 0x14, 0x2D, 2,
            0, 1, 0, 0, 0, 0, 0x00080800, 0,
            0x00388EF7, 0x63F7, 0x00407FFF, 0x20FF,
            0x8FFF, 0x003064FF, 0x7F60A0FF, 0x280000FF,
            0x003064FF, 0, 0, 0, zero_vector
        );
        func_005FD330(2, 0, moby, 0x2125);
        flying_rider_destroy(moby);
    } else {
        func_0057F180(moby, 5, -1);
        func_005786C0(moby);
        if (vars->is_following == 0) {
            if (vars->f470 != NULL) {
                vars->position = vars->f470->f440;
                vars->is_following = 1;
            }
        } else if (vars->f470 != NULL) {
            vars->position = func_0056BA20(vars->f470->f440, vars->position, 0.9f);
        }
    }
}
