/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x26E4];
    void *f26E4;
} Hero;

typedef struct {
    vu0_q f0;
    vu0_q f10;
    vu0_q f20;
    vu0_q f30;
    s32 f40;
    s32 f44;
    s32 f48;
    s16 f4C;
    s8 f4E;
    s8 f4F;
    s32 f50;
    u8 pad54[4];
    f32 f58;
    u8 pad5C[4];
    s32 f60;
    s32 f64;
    u8 pad68[8];
    s32 f70;
    u8 pad74[0x92 - 0x74];
    s16 f92;
    u8 pad94[0xA0 - 0x94];
    Hero *fA0;
    s32 fA4;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0xF];
    u8 f30;
    u8 pad31;
    u16 f32;
    u16 f34;
    u8 pad36[0xAC - 0x36];
    Vars *fAC;
    u8 padB0[8];
    s32 fB8;
} Moby;

s32 D_00221914[1] = {0x640};
extern Moby *moby_spawn(s32, s32);
extern void moby_delete(Moby *);
extern void moby_update_bounds(void *);
extern void moby_set_state(void *, s32, s32);
extern s32 func_004EA7C0(Moby *, vu0_q *, void *, f32, f32, f32);
extern s32 weapon_get_level(void *, s32);
extern void func_00549840(void *, s32, s32);
extern void func_L01_0046EB00(Moby *);
extern s32 func_L01_00636D78(Moby *, s32);

/* Sets a vector to the forward direction (1, 0, 0). */
static __inline__ void set_forward(vu0_q *v) {
    vu0_q r;
    __asm__("qmtc2 $0, %0" : "=j"(r));
    *v = r;
    *v = vu0_set_x(*v, vu0_const_x(0x3F800000));
}

// Spawn a shot for the owner at pos with the given velocity, carried by the hero that fired it.
Moby *func_L01_00470630(s32 owner, vu0_q *pos, vu0_q *velocity, Hero *hero) {
    Moby *moby = moby_spawn(0x24F8, 0xB0);
    Vars *vars;
    s32 sound;

    if (moby != 0 && hero != 0) {
        vars = moby->fAC;
        moby->f32 = 0xFF;
        moby->f30 = 0xFF;
        moby->f34 |= 0x100;
        moby->f20 = 0;
        moby_set_state(moby, 0, -1);
        vars->fA0 = hero;
        moby->f10 = *pos;
        vars->f0 = *velocity;
        func_L01_0046EB00(moby);
        func_00549840(moby, 9, weapon_get_level(vars->fA0->f26E4, 9));
        if (weapon_get_level(vars->fA0->f26E4, 9) >= 0x62) {
            vars->fA4 = 2;
        } else if (weapon_get_level(vars->fA0->f26E4, 9) >= 9) {
            vars->fA4 = 1;
        }
        vars->f60 = 0x1E;
        vars->f4C = 1;
        vars->f64 = 0;
        vars->f50 = 0;
        vars->f44 = 0;
        vars->f40 = D_00221914[0];
        vars->f92 = 0;
        set_forward(&vars->f10);
        vars->f30 = vars->f10;
        vars->f20 = vars->f10;
        vars->f58 = 0.026179941f;
        moby->fB8 = owner;
        sound = func_L01_00636D78(moby, 0);
        vars->f48 = sound;
        if (sound != -1) {
            s32 handle = func_004EA7C0(moby, &moby->f10, vars->fA0, 1.0f, 1.0f, 1.0f);

            vars->f4E = -1;
            vars->f70 = 0;
            vars->f4F = handle;
            moby_update_bounds(moby);
            return moby;
        }
        moby_delete(moby);
        return 0;
    }
    return 0;
}
