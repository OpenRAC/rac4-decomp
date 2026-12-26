#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef int Vec128 __attribute__((mode(TI)));

typedef struct Obj Obj;
typedef struct ObjVt {
    u8 pad0[0x3C];
    Vec128 (*f3C)(s32);
} ObjVt;
typedef struct Vars {
    u8 pad0[0x1D8];
    s32 f1D8;
    u8 pad1DC[0x204 - 0x1DC];
    ObjVt *f204;
} Vars;
typedef struct Info {
    u8 pad0[0x10];
    s32 f10;
} Info;
typedef struct Type0 {
    u8 pad0[0x18];
    s32 f18;
    s32 f1C;
} Type0;

extern s32 func_00596F28(s32);
extern Info *func_005A16E8(s32);
extern s32 func_L00_005A38F8(Vec128 *, u8 *, s32, s32, s32);
extern void moby_get_aim_point(s32, u8 *, s32);
extern Type0 trace_result;
extern u8 *hero_pointers[10];

/* Returns 1 when the line test from the mount's point toward its point of interest fails, hits
   nothing, or hits a vehicle-type moby or the one the mounted hero is using; otherwise 0. */
s32 mounted_gun_has_line_of_fire(u8 *moby) {
    u8 to[16];
    Vec128 from;
    Vars *vars;
    Info *target_info;
    u8 *p;
    s32 i;
    s32 hero_moby;

    hero_moby = 0;
    vars = *(Vars **)(moby + 0xAC);
    target_info = func_005A16E8(vars->f1D8);
    moby_get_aim_point(target_info->f10, to, 0);
    from = vars->f204->f3C(vars->f1D8);
    for (i = 0, p = hero_pointers[0]; i < 10; p = hero_pointers[++i]) {
        if (p != NULL && *(s32 *)(p + 0x2EF0) == target_info->f10 && *(u8 **)(p + 0x2EF4) != NULL) {
            hero_moby = *(s32 *)(*(u8 **)(p + 0x2EF4) + 0x2B0);
        }
    }
    if (func_L00_005A38F8(&from, to, 2, vars->f1D8, 0) == 0 || trace_result.f1C == 0 ||
        (trace_result.f18 != 0 &&
         (func_00596F28(trace_result.f18) != 0 || (hero_moby != 0 && trace_result.f18 == hero_moby)))) {
        return 1;
    }
    return 0;
}
