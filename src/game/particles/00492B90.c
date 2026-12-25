#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    f32 x, y, z;
    f32 fC;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
} Type2;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    s32 f4;
    s8 f8;
    u8 f9;
    s16 fA;
    f32 fC;
    u128 f10;
    Type2 f20;
} Type1;

extern s32 rand_int(s32 a0, s32 a1);
extern f32 rand_range(f32 a0, f32 a1);
extern f32 rand_angle(void);
extern f32 water_surface_height(u128 a0, s32 a1);
extern void *func_00490968(s32);
extern s32 is_online_game;
extern u8 *D_002709A0[];
extern void *hero_list[];

/* Allocates a particle of type 0x22 with random size, lifetime and spin and stores a floor
   height for it; a height of -1 takes it from a player standing there or from the ground below.
   Returns it, or 0. */
Type1 *func_00492B90(u128 *position, f32 *velocity, s32 color, f32 size_scale, f32 floor_height) {
    Type1 *particle = func_00490968(0x22);
    if (particle != 0) {
        Type2 *vars;
        particle->f4 = color;
        particle->f1 = 0;
        vars = &particle->f20;
        particle->f9 = 0x44;
        particle->f3 = 0x44;
        vars->fC = rand_range(0.75f, 1.25f) * size_scale;
        particle->fC = 5250.0f;
        particle->f8 = rand_int(-10, 10) - 0x80;
        particle->f2 = *D_002709A0[0];
        particle->fA = rand_int(70, 140);
        if (floor_height == -1.0f) {
            if (is_online_game == 0) {
                void **q;
                void *e;
                s32 i;
                s32 t;
                q = hero_list;
                e = *q;
                t = 0x30;
                i = 9;
                do {
                    if (e != 0) {
                        if (*(s32 *)((u8 *)e + 0x25CC) == t) {
                            vars->f10 = *(f32 *)((u8 *)e + 0xA8) + 0.4f;
                        } else {
                            vars->f10 = *(f32 *)((u8 *)e + 0x2E0);
                        }
                    }
                    q++;
                    i--;
                    e = *q;
                } while (i >= 0);
            } else {
                vars->f10 = water_surface_height(*position, 0);
            }
        } else {
            vars->f10 = floor_height;
        }
        vars->f14 = rand_angle();
        vars->f18 = rand_range(0.0290888231f, 0.116355292f);
        vars->f1C = rand_range(0.00833333377f, 0.0233333334f);
        vars->x = velocity[0];
        vars->y = velocity[1];
        vars->z = velocity[2];
        particle->f10 = *position;
    }
    return particle;
}
