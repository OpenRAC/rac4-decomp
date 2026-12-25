/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x74];
    s32 kind;
    u8 pad78[0x204 - 0x78];
    u8 *f204;
    u8 *f208;
} Level;

extern Level scripted_scene;
extern u8 draw_callbacks[4];
extern u8 D_00222C20[4];
extern u8 D_003B3CC0[];
extern u8 D_003B3CE0[];
extern u8 D_003B3D00[];
extern u8 D_003B3D20[];
extern u8 D_003B3D40[];
extern u8 D_003B3D60[];
extern vu0_q D_0021E350;
vu0_q *D_0021E360[1] = { &D_0021E350 };
extern void func_L01_0052F558(u8 *, s32);
extern void func_L01_0052FEC8(void);
extern void func_00449A28(void *, void (*)(void), u8 *);
extern void effect_spawn_spark_burst(void *, vu0_q, vu0_q, f32, f32, f32, s32, s32, s32, s32, s32);

/* Picks the screen layout for the current level kind, registers its two draw hooks and, on three kinds, emits the glow. */
void func_L01_00530A00(void) {
    u8 *first;
    u8 *second;
    s32 kind;

    if (scripted_scene.kind == 0x57) {
        func_L01_0052F558(D_003B3CC0, 1);
    } else if (scripted_scene.kind == 0xB7) {
        func_L01_0052F558(D_003B3CE0, 1);
    } else if ((u32)(scripted_scene.kind - 0x117) < 0xB) {
        func_L01_0052F558(D_003B3D00, 0);
    } else if (scripted_scene.kind == 0x1CA) {
        func_L01_0052F558(D_003B3D20, 1);
    } else if (scripted_scene.kind == 0x28A) {
        func_L01_0052F558(D_003B3D40, 1);
    } else if (scripted_scene.kind == 0x76C) {
        func_L01_0052F558(D_003B3D60, 1);
    }
    second = scripted_scene.f208;
    first = scripted_scene.f204;
    func_00449A28(draw_callbacks, func_L01_0052FEC8, second);
    func_00449A28(draw_callbacks, func_L01_0052FEC8, first);
    kind = scripted_scene.kind;
    if (kind == 0x636 || kind == 0x659 || kind == 0x660) {
        vu0_q *frame = (vu0_q *)(first + 0xC0);
        vu0_q pos;

        pos = *(vu0_q *)(first + 0x10);
        pos = vu0_add_xyz(pos, vu0_scale_xyz(frame[2], vu0_const_x(0x3FB33333)));
        pos = vu0_sub_xyz(pos, vu0_scale_xyz(frame[1], vu0_const_x(0x3DA3D70A)));
        effect_spawn_spark_burst(D_00222C20, pos, *D_0021E360[0], 0.05f, 0.020000001f, 0.0f, 0xA, 0xC, 0x19, 0x40003CFF, 0);
    }
}
