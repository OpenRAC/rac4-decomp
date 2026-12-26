/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division -mvu0-use-vf0-vf2 */
/* C adapted from the rac3 decomp. */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"


typedef int s128 __attribute__((mode(TI)));

typedef int s128_00462FD0 __attribute__((mode(TI)));

typedef int Q_004668A0 __attribute__((mode(TI)));

typedef int Quad_4669B0 __attribute__((mode(TI)));

typedef int Q_00466E40 __attribute__((mode(TI)));

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec_466F50;

typedef int Q_00468468 __attribute__((mode(TI)));

typedef int Q_00468A68 __attribute__((mode(TI)));


typedef int Q_00469C18 __attribute__((mode(TI)));
typedef struct {
    Q_00469C18 velocity;
    f32 phase;
    s16 h14, h16;
    u8 type;
    u8 pad[3];
    s32 value;
} SplitSmokeVars;
extern u8 *particle_texture_tables[];

static __inline__ s32 remainder_00469C18(s32 value, s32 divisor) {
    return value % divisor;
}
/* Spawns a gray smoke particle of type 0x2A at a position with a velocity; returns it, or 0 when
   none is free. */
u8 *particle_spawn_fading_split_smoke(Q_00469C18 *position, Q_00469C18 *velocity, u8 type, s32 value) {
    extern u8 *func_L00_00607800(s32);
    extern u32 func_L00_005EA8B8(f32, f32, f32, f32);
    extern f32 func_L00_005E6118(f32, f32);
    extern u8 random_next_int(void);
    u8 *particle = func_L00_00607800(42);
    SplitSmokeVars *vars;
    if (particle != 0) {
        *(Q_00469C18 *)(particle + 0x10) = *position;
        vars = (SplitSmokeVars *)(particle + 0x20);
        *(Q_00469C18 *)(particle + 0x20) = *velocity;
        *(u32 *)(particle + 4) = func_L00_005EA8B8(0.7f, 0.7f, 0.7f, 0.08f);
        particle[1] = 0;
        particle[9] = 0x44;
        particle[3] = 0x44;
        vars->phase = func_L00_005E6118(0.0f, 1.0f);
        particle[8] = (s32)(vars->phase * 256.0f);
        particle[2] = particle_texture_tables[0][random_next_int() & 7];
        vars->type = type;
        vars->h14 = 0;
        vars->h16 = 0;
        if (type < 5) {
            *(f32 *)(particle + 0xC) = func_L00_005E6118(7000.0f, 10000.0f);
            *(s16 *)(particle + 0xA) = 18 - remainder_00469C18(random_next_int(), 15);
        } else {
            *(s16 *)(particle + 0xA) = 18;
            *(f32 *)(particle + 0xC) = 10000.0f;
        }
        vars->value = value;
    }
    return particle;
}
