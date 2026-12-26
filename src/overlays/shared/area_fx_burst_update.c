#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad000[0x1A0];
    u8 *f1A0;
} PalParticleTable;

typedef struct {
    u8 pad00[0x20];
    u8 f20;
    u8 pad21[0xBC - 0x21];
    s16 fBC;
} Target;

typedef struct {
    s32 f0;
    s32 frames_left;
    void *f8;
    void *fC;
    s32 f10;
    s32 target_class_id;
    Target *target;
    u8 *f1C;
} AreaBurstVars;

typedef struct {
    u8 pad00[0x10];
    u128 f10;
    u8 f20;
    u8 pad21[0xAC - 0x21];
    AreaBurstVars *fAC;
} Obj;

extern void func_L00_005B0038(void *, void *, s32);
extern s32 func_L00_005BC980(void *);
extern f32 func_L00_005BCE00(f32);
extern void func_L00_005CBF20(s32);
extern void func_L00_005DD4A0(void *);
extern void func_L00_005DE048(void *, s32, void *);
extern s32 func_L00_005E60D0(s32, s32);
extern void *particle_type_61_spawn(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, f32 f0, f32 f1, f32 f2);
extern s32 func_L00_0066D2C8(s32, s32, u8 *, s32);
extern void area_fx_held_sparks_spawn(Obj *);
extern void area_fx_spiral_add(Obj *);
extern void area_fx_orbit_sparks_update(Obj *);
extern void area_fx_pushed_sparks_update(Obj *);
extern void screen_white_fade_draw(u8 *);
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);
extern u8 draw_callbacks[4];
extern u8 D_00222B50[8];
extern PalParticleTable particle_texture_table;

// Runs a charge-and-burst effect attached to a target: starts, sprays particles, then frees itself.
void area_fx_burst_update(Obj *obj) {
    AreaBurstVars *vars;
    Target *target;

    vars = obj->fAC;
    if (vars->f1C != 0) {
        *vars->f1C = 1;
    }
    target = vars->target;
    if (target == 0 || target->f20 == 0xFE || target->f20 == 0xFD || target->fBC != vars->target_class_id) {
        *vars->f1C = 0;
        vars->frames_left = 0;
        moby_set_state_level((u8 *)obj, 4, -1);
    } else {
        func_L00_005DE048(target, 0, &obj->f10);
    }
    switch (obj->f20) {
    case 0:
        obj->f20 = 3;
        vars->frames_left = 0x78;
        func_L00_0066D2C8(0x2E, 0x100, (u8 *)obj, 0x23F7);
        break;
    case 3: {
        u128 pos;
        s32 i;

        if ((vars->frames_left & 7) == 0) {
            area_fx_spiral_add(obj);
        }
        func_L00_005BC980(&vars->frames_left);
        area_fx_held_sparks_spawn(obj);
        func_L00_005DE048(vars->target, 0, &pos);
        for (i = 1; i >= 0; i--) {
            s32 n = func_L00_005E60D0(0xA, 0x14);
            u8 *part = particle_type_61_spawn((s32)&pos, (s32)D_00222B50, n, 0x72E3EC, func_L00_005E60D0(-1, -3),
                                         0x30, 0, 0, 31500.002f, 157500.0f, -0.00027777778f);
            if (part != 0) {
                part[2] = particle_texture_table.f1A0[func_L00_005E60D0(0, 3)];
            }
        }
        if (vars->frames_left < 0x29) {
            obj->f20 = 4;
        }
        break;
    }
    case 4:
        if (func_L00_005BC980(&vars->frames_left) != 0 && vars->f0 == 0) {
            if (vars->f8 != 0) {
                func_L00_005DD4A0(vars->f8);
            }
            if (vars->fC != 0) {
                func_L00_005DD4A0(vars->fC);
            }
            if (vars->f10 != -1) {
                func_L00_005CBF20(vars->f10);
            }
            *vars->f1C = 0;
            func_L00_005DD4A0(obj);
            return;
        }
        break;
    }
    func_L00_005BCE00((1.0f - (f32)vars->frames_left / 120.0f) * 6.2831855f - 3.1415927f);
    area_fx_orbit_sparks_update(obj);
    area_fx_pushed_sparks_update(obj);
    func_L00_005B0038(draw_callbacks, screen_white_fade_draw, (s32)obj);
}
