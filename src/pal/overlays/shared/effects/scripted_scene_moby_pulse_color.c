#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x60];
    s32 color;
    u8 pad64[0x58];
    s16 class_id;
} Type1;

typedef struct {
    u8 pad0[0x74];
    s32 time;
    u8 pad78[0x178];
    Type1 *mobys[1];
} Type2;

typedef struct {
    u8 pad0[9];
    u8 f9;
} Type3;

extern Type2 scripted_scene[];
extern f32 angle_add_pal(f32 angle, f32 step);
extern f32 math_sin(f32 angle);
extern u32 color_mix_pal(u32 color, u32 target, f32 blend);
extern void moby_joint_world_position_pal(void *, s32, void *);
extern Type3 *func_L00_006195F0__pal(void *pos, s32 a1, s32 color, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3,
                                s32 s0, s32 s1, f32 f12, f32 f13, f32 f14);

static inline f32 noise(s32 seed)
{
    s32 h = seed ^ (seed << 13);

    return 1.0f - (f32)((h * (h * h * 0x3D73 + 0xC0AE5) + 0x5208DD0D) & 0x7FFFFFFF) * 9.31322575e-10f;
}

/* Blends a scripted scene moby's color between two colors (0 picks a default) by the sine of an
   angle that advances with the scene time, offset per moby. For moby class 10 it also spawns a
   particle at joint 1 with that value as alpha. */
void scripted_scene_moby_pulse_color(s32 index, s32 period, u32 color, u32 target)
{
    f32 angle;
    Type1 *moby;
    Type3 *particle;
    f32 joint_position[4];
    f32 *position;

    angle = angle_add_pal((f32)(scripted_scene[0].time % period) / period * 2.0f * 3.14159274f - 3.14159274f,
                          noise(index * period) * 3.14159274f);
    moby = scripted_scene[0].mobys[index];
    moby->color = color_mix_pal(color ? color : 0x60606060, target ? target : 0x20202020,
                              (math_sin(angle) + 1.0f) * 0.5f);
    if (moby->class_id == 10) {
        position = joint_position;
        moby_joint_world_position_pal(moby, 1, position);
        particle = func_L00_006195F0__pal(position, 0, (s32)((math_sin(angle) + 1.0f) * 0.5f * 112.0f) << 24 | 0x202080,
                              -1, 1, 2, 0, -1, 0, 0, 8400.0f, 0.1f, 1.0f);
        if (particle != NULL) {
            particle->f9 = 0x30;
        }
    }
}
