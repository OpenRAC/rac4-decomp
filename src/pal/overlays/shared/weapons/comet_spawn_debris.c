#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u32 full, high, half, low;
} Colors;

typedef struct {
    u8 pad00[0x24];
    f32 speed;
} Shape;

typedef struct {
    u8 pad00[0x24];
    Shape *shape;
    u8 pad28[0x48];
    f32 speed;
} Debris;

f32 D_L01_002212CC = 0.7f;
f32 D_L01_002212D0 = 0.85f;
f32 D_L01_002212D4 = 1.55f;
s32 D_L01_002212D8 = 30;
s32 D_L01_002212DC = 30;
s32 D_L01_002212E0 = 34;
s32 D_L01_002212E4 = 40;
extern f32 D_002213EC;
extern s32 D_00223220;
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern vu0_q vector_from_angles_pal(void *, f32, f32, f32);
extern Debris *debris_particle_spawn(vu0_q *, vu0_q *, s32, s32, s32, s32, Colors *, s32, s32, s32, f32, f32);

/* Packs a colour with all four channels scaled by k. */
static inline u32 pack(f32 a, f32 b, f32 g, f32 r, f32 k)
{
    return ((u32)(s32)(a * k) << 24) | ((u32)(s32)(b * k) << 16) |
        ((u32)(s32)(g * k) << 8) | (u32)(s32)(r * k);
}

/* Throws one piece of debris up from the object, in four shades of the level's colour. */
void comet_spawn_debris(u8 *moby)
{
    u8 *vars = *(u8 **)(moby + 0xAC);
    s32 kind = 0;
    s32 low = 0;
    f32 speed = rand_range(10.0f, 20.0f) * 0.020000001f * D_L01_002212CC;
    f32 yaw = rand_angle();
    f32 pitch = rand_range(0.43633232f, 0.7853982f);
    vu0_q velocity = vector_from_angles_pal(&D_00223220, speed, yaw, pitch);
    Colors colors = {
        pack(D_L01_002212E4, D_L01_002212E0, D_L01_002212DC, D_L01_002212D8, 1.0f),
        pack(D_L01_002212E4, D_L01_002212E0, D_L01_002212DC, D_L01_002212D8, 0.75f),
        pack(D_L01_002212E4, D_L01_002212E0, D_L01_002212DC, D_L01_002212D8, 0.5f),
        pack(D_L01_002212E4, D_L01_002212E0, D_L01_002212DC, D_L01_002212D8, 0.25f),
    };
    Debris *debris;

    if (rand_below(3) && D_002213EC < 0.8f) {
        low = 1;
        kind = 2;
    }
    debris = debris_particle_spawn((vu0_q *)(vars + 0x10), &velocity, rand_int(100, 125), kind, low,
                           0x80404850, &colors, 0, 50, 120, 1.0f, 14.6f);
    if (debris != 0) {
        debris->speed = debris->shape->speed * rand_range(D_L01_002212D0, D_L01_002212D4);
    }
}
