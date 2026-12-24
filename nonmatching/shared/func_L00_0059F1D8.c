/* Not matching yet: SIZE ours 1784 / disc 1780 (tools/try_func.py func_L00_0059F1D8 --diff). Not part of the build. */
/* cflags: @ee32-040921 -O2 -G0 */
#include "vu0.h"
extern void func_0038DBD8(s32, s32, f32);
typedef struct { u8 pad0[0x50]; void *f50; u8 pad54[0x460 - 0x54]; } CameraViewSlot;
extern CameraViewSlot D_00222480[];
extern void func_0038DAB8(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern void func_0038CF68(s32 a, s32 b, f32 x);
extern f32 func_003C4138(f32 *, f32, f32);
extern f32 func_0038CF00(void *, void *);
extern void func_003860A8(f32 *, void *);
extern long func_00389598(s32);
extern void func_0038BCD8(f32, f32, f32, f32, f32, s32, s32, long, s32, s32, s32, s32, f32, f32);
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3813E0;
typedef struct {
    u8 p0[0x5F0];
    s32 f1430;
    u8 p1434[0x2C];
    u8 *f1460;
    f32 f1464;
    f32 f1468;
} S_3813E0;
typedef struct { f32 f0; s16 h4; u8 p6[0xA]; f32 f10; } TargetHealth;
extern S_3813E0 D_001A4BE0;
extern f32 D_0021E350, D_0021E354, D_0021E2FC, D_0021E300, D_0021E334, D_0021E338, D_001D5830, D_001D5834;
extern s32 D_0021E308, D_0021E318;
extern f32 D_0021E328;
extern s32 D_001D580C, D_001D5810, D_001D5814, D_001D5818, D_001D581C, D_001D5820, D_001D5824, D_001D5828, D_001D582C;
extern s32 D_001D4BD0_003856B8, D_001D4BD4_003856B8;
extern TargetHealth *func_00382348(u8 *);
extern f32 func_0038D160(f32, f32);
extern void func_0038C500(s32, s32, s32, s32, s32 *, s32 *, s32, s32, f32, f32);

void func_L00_0059F1D8(void) {
    f32 scr[4];
    f32 pos[2114];
    V4_3813E0 v;
    s32 rgb4[4];
    s32 clr2[4];
    u8 *target;
    TargetHealth *target_info;
    f32 max_health, health, radius, size;
    s32 i;
    if (D_001A4BE0.f1430 == 0 && D_001A4BE0.f1464 == 0.0f) return;
    if (D_001A4BE0.f1430 != (s32)D_001A4BE0.f1460) {
        func_003C4138(&D_001A4BE0.f1464, 0.0f, D_0021E300 * 0.016704103f);
        if (D_001A4BE0.f1464 <= 0.0f) D_001A4BE0.f1460 = (u8 *)D_001A4BE0.f1430;
    } else if (D_001A4BE0.f1430 != 0 && D_001A4BE0.f1464 < 1.0f) {
        func_003C4138(&D_001A4BE0.f1464, 1.0f, D_0021E300 * 0.016704103f);
        D_001A4BE0.f1468 = ((f32 (*)(f32, f32))func_0038DAB8)(D_001A4BE0.f1468, D_0021E338 * 0.017453292f * 0.016704103f);
    }
    D_001A4BE0.f1468 = ((f32 (*)(f32, f32))func_0038DAB8)(D_001A4BE0.f1468, D_0021E338 * 0.017453292f * 0.016704103f);
    target = D_001A4BE0.f1460;
    if (target == 0) return;
    if (D_001A4BE0.f1464 == 0.0f) return;
    health = 0.0f;
    target_info = func_00382348(target);
    max_health = health;
    if (target_info != 0) {
        func_0038CF68((s32)&v, (s32)(target + 0xE0), target_info->f10);
        vec_add_ab(&v, &v, target + 0x10);
        max_health = (f32)target_info->h4;
        health = target_info->f0;
    } else {
        v = *(V4_3813E0 *)(target + 0x10);
    }
    radius = 0.0625f;
    func_003860A8(scr, &v);
    pos[0] = (scr[0] - (f32)D_001D4BD0_003856B8) * 0.75f;
    pos[1] = (scr[1] - (f32)D_001D4BD4_003856B8) * 0.75f;
    if (target_info != 0) radius = target_info->f10;
    if (radius > 2.0f) radius = 2.0f;
    size = func_0038D160(func_0038CF00(D_00222480, target + 0x10), radius) * D_0021E350;
    if (size > D_0021E354) size = D_0021E354;
    else if (size < D_0021E2FC) size = D_0021E2FC;
    for (i = 0; i < 3; i++) {
        f32 ring_angle, ring_size;
        long tex;
        s32 rgba;
        switch (i) {
        case 0: ring_angle = D_001A4BE0.f1468; break;
        case 1: ring_angle = -D_001A4BE0.f1468; break;
        case 2114: default: ring_angle = D_0021E334 * 0.017453292f; break;
        }
        tex = func_00389598(i + 0x33);
        rgba = ((s32 (*)(s32, s32, f32))func_0038DBD8)((&D_0021E318)[i], (&D_0021E308)[i], D_001A4BE0.f1464);
        ring_size = (((&D_0021E328)[i] - 1.0f) * (1.0f - D_001A4BE0.f1464) + 1.0f) * size;
        func_0038BCD8(pos[0], pos[1], ring_size, ring_size, ring_angle, 0x40, 0x40, tex, 0xFFFFF3, rgba, 0, 0, 0.0f, 0.0f);
        func_0038BCD8(pos[0], pos[1], ring_size, ring_size, ((f32 (*)(f32, f32))func_0038DAB8)(ring_angle, 1.5707964f), 0x40, 0x40, tex, 0xFFFFF3, rgba, 0, 0, 0.0f, 0.0f);
        func_0038BCD8(pos[0], pos[1], ring_size, ring_size, ((f32 (*)(f32, f32))func_0038DAB8)(ring_angle, 3.1415927f), 0x40, 0x40, tex, 0xFFFFF3, rgba, 0, 0, 0.0f, 0.0f);
        func_0038BCD8(pos[0], pos[1], ring_size, ring_size, func_0038DB00(ring_angle, 1.5707964f), 0x40, 0x40, tex, 0xFFFFF3, rgba, 0, 0, 0.0f, 0.0f);
    }
    if (max_health != 0.0f) {
        long x, y;
        f32 arc_half;
        f32 health_end;
        s32 rgba;
        clr2[0] = D_001D5810;
        clr2[1] = D_001D5814;
        clr2[2114] = D_001D5818;
        clr2[3] = D_001D581C;
        rgba = ((s32 (*)(s32, s32, f32))func_0038DBD8)(D_001D5828 & 0xFFFFFF, D_001D5828, D_001A4BE0.f1464);
        rgb4[3] = rgba;
        rgb4[2114] = rgba;
        rgb4[1] = rgba;
        rgb4[0] = rgba;
        x = (s32)scr[0];
        y = (s32)scr[1];
        arc_half = D_001D5834 * func_0038D160(D_001D5830, max_health);
        func_0038C500(x, y, (s32)(size * (f32)D_001D5820), (s32)(size * (f32)D_001D5824), rgb4, clr2, D_001D580C, 0x10, arc_half, -arc_half);
        rgba = ((s32 (*)(s32, s32, f32))func_0038DBD8)(D_001D582C & 0xFFFFFF, D_001D582C, D_001A4BE0.f1464);
        rgb4[3] = rgba;
        rgb4[2114] = rgba;
        rgb4[1] = rgba;
        rgb4[0] = rgba;
        health_end = arc_half - (arc_half + arc_half) * (health / max_health);
        func_0038C500(x, y, (s32)(size * (f32)D_001D5820), (s32)(size * (f32)D_001D5824), rgb4, clr2, D_001D580C, 0x10, arc_half, health_end);
    }
}
