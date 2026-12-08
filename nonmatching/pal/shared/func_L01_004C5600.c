/* Not matched: PAL SCES_532.85.
 * Exact, but only with a steering reuse of the local r.
 * Matches only through a steering reuse of the local r for the +0x60 test (`r = vars->f60; if (r != 0)`),
 * which puts the load in $v1; `if (vars->f60)` loads it into $v0 (2 words differ).
 * Reproduce: python3 tools/check_func.py --version pal func_L01_004C5600 nonmatching/pal/shared/func_L01_004C5600.c --diff
 */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad00[0x10];
    u128 f10;
} Target;

typedef struct {
    u8 pad00[0x50];
    u128 f50;
    s32 f60;
    u8 pad64[0x74 - 0x64];
    s32 f74;
    u8 pad78[0xA0 - 0x78];
    Target *fA0[1];
    u8 padA4[0x348 - 0xA4];
    f32 f348;
    u8 pad34C[0x38F - 0x34C];
    u8 f38F;
    u8 pad390[0x48A - 0x390];
    u8 f48A;
    u8 pad48B[0x4B0 - 0x48B];
    s32 f4B0;
    u8 pad4B4[0x4BD - 0x4B4];
    u8 f4BD;
    u8 pad4BE[0x4E0 - 0x4BE];
    u128 f4E0;
} Vars;

typedef struct {
    u8 pad00[0x20];
    u8 state;
    u8 pad21[0xAC - 0x21];
    Vars *vars;
} Obj;

extern s32 func_L01_005B2560(void *);
extern s32 func_004E1F90(s32 arg0, s32 arg1, void *arg2);
extern void func_L01_004C5168(Obj *);
extern void func_L01_00598028(Obj *, f32, f32, f32);
extern void func_L00_005F15B8(s32 arg0);
extern void func_L01_005A5EB0(void *);
extern s32 func_00453CE8(s32 *);

// Outside states 8, 9 and 11: clears the target flag, reacts to func_L01_005B2560's result,
// calls func_L01_004C5168 and returns 1 once +0x348 is down to zero; otherwise updates the
// object, copies the target position (block +0x50, or the slot +0x74 object's position) to
// +0x4E0 and clears the +0x4B0 timer when it runs out. Returns 0.
s32 func_L01_004C5600(Obj *obj) {
    Vars *vars = obj->vars;
    Target *t;
    u128 q;
    s32 r;

    vars->f48A = 0;
    if (obj->state == 11 || obj->state == 9) {
        return 0;
    }
    if (obj->state == 8) {
        return 0;
    }
    vars->f4BD = 0;
    r = func_L01_005B2560(obj);
    if (r == 2) {
        func_004E1F90(5, 0, obj);
    } else if (r >= 2) {
        func_004E1F90(0, 0, obj);
    }
    if (vars->f348 <= 0.0f) {
        func_L01_004C5168(obj);
        return 1;
    }
    func_L01_00598028(obj, 32.0f, -1.0f, 0.0f);
    func_L00_005F15B8((s32)obj);
    func_L01_005A5EB0(obj);
    r = vars->f60;
    if (r != 0) {
        q = vars->f50;
        vars->f4BD = 1;
        vars->f4E0 = q;
    } else if (vars->f74 >= 0) {
        t = vars->fA0[vars->f74];
        if (t != NULL) {
            q = t->f10;
            vars->f4BD = 1;
            vars->f4E0 = q;
        }
    }
    if (vars->f4B0 >= 0 && func_00453CE8(&vars->f4B0) != 0) {
        vars->f38F = 0;
        vars->f4B0 = -1;
    }
    return 0;
}
