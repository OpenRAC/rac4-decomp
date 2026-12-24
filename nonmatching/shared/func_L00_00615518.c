/* Not matching yet: SIZE ours 1704 / disc 1724 (tools/try_func.py func_L00_00615518 --diff). Not part of the build. */
/* cflags: -fno-schedule-insns -fno-schedule-insns2 */
#include "vu0.h"
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) vu0_v4;
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    f32 target;
    f32 base;
    s32 b;
    s32 a;
    f32 scale;
} Sub;
typedef struct {
    char pad0[0x4];
    s32 result;
    char pad8[0xA - 0x8];
    s16 timer;
    f32 out;
    char vec[0x20 - 0x10];
    Sub sub;
} Obj;
extern s32 func_00382468(s32);
extern f32 func_003824E0(f32, f32);
extern void func_003CD250(Obj *);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_0038CB00(s16 *);
extern int func_003D3CB0(void *, void *, int, int, int);
typedef struct {
    f32 x, y, z, w;
    f32 roll_turns;
    s16 h14;
    s16 h16;
    u8 flags;
    s32 skip_moby;
} WispData;
typedef struct {
    u8 b0, b1, b2, b3;
    s32 c4;
    u8 b8, b9;
    s16 hA;
    f32 fC;
    vu0_v4 pos;
    WispData q;
} WispParticle;
typedef struct {
    u128_t v;
    s32 w30;
    s32 w34;
    s32 w38;
    f32 f3C;
    s32 w40;
} WispHitInfo;
extern u8 *D_00276860[];

void func_L00_00615518(WispParticle *particle) {
    extern s32 func_0038CB00(s16 *);
    extern void func_003CD250(Obj *);
    extern f32 func_003824E0(f32, f32);
    extern void func_0038CE20(void *, void *, f32);
    extern s32 func_00382468(s32);
    extern int func_003D3CB0(void *, void *, int, int, int);
    extern WispParticle *func_L01_0046F148_0046F2B8(u128_t *, u128_t *, u8, s32);
    WispData *data = &particle->q;
    vu0_v4 next_pos;
    vu0_v4 prev_pos;
    WispHitInfo hit_info;
    WispParticle *child;
    u8 *textures;
    f32 spread;
    f32 f;
    f32 spin_direction;
    f32 phase;
    s32 hit_world;
    s32 n;
    u8 flags;
    s32 flag_bits;

    if (particle->hA != 0 && func_0038CB00(&particle->hA)) {
        data->flags |= 0x88;
        spread = particle->fC / 0.199928284f;
        particle->fC *= 900300.812f;
        func_0038CE20(&next_pos, data, func_003824E0(0.5f, 0.797656238f));
        prev_pos.x = particle->pos.x + func_003824E0(-spread, spread);
        prev_pos.y = particle->pos.y + func_003824E0(-spread, spread);
        prev_pos.z = particle->pos.z + func_003824E0(-spread, spread);
        next_pos.x += func_003824E0(-data->x * 0.702343762f, data->x * 0.702343762f);
        next_pos.y += func_003824E0(-data->y * 0.702343762f, data->y * 0.702343762f);
        next_pos.z += func_003824E0(-data->z * 0.702343762f, 0.0f);
        child = func_L01_0046F148_0046F2B8((u128_t *)&prev_pos, (u128_t *)&next_pos, 0x88, data->skip_moby);
        if (child != 0) {
            child->hA = 2;
            child->fC = particle->fC;
        }
        func_0038CE20(data, data, func_003824E0(0.5f, 0.797656238f));
        data->x += func_003824E0(-data->x * 0.702343762f, data->x * 0.702343762f);
        data->y += func_003824E0(-data->y * 0.702343762f, data->y * 0.702343762f);
        data->z += func_003824E0(-data->z * 0.702343762f, 0.0f);
        particle->pos.x += func_003824E0(-spread, spread);
        particle->pos.y += func_003824E0(-spread, spread);
        particle->pos.z += func_003824E0(-spread, spread);
    }
    textures = D_00276860[0];
    n = particle->b2 - textures[0];
    particle->b2 = textures[(particle->hA + data->h16 + n) & 7];
    hit_world = 0;
    vec_add_ab(&next_pos, &particle->pos, data);
    if (data->h14 >= 3) {
        vec_sub_ab(&prev_pos, &particle->pos, data);
    } else {
        *(u128_t *)&prev_pos = *(u128_t *)&particle->pos;
    }
    func_0038CE20(&hit_info, &hit_info, 0.01f);
    flags = data->flags;
    if (flags & 8) {
        if ((particle->c4 & 0xFF000000) == 0) {
            func_003CD250((Obj *)particle);
            return;
        }
        data->flags = flags | 8;
        if (func_00382468(3) == 0) {
            hit_world = func_003D3CB0(&prev_pos, &next_pos, 0, data->skip_moby, 0) != 0;
        }
    } else {
        hit_info.w30 = data->skip_moby;
        hit_info.f3C = 1.0f;
        hit_info.v = *(u128_t *)data;
        hit_info.w34 = 1;
        hit_info.w40 = 1;
        if (func_00382468(3) == 0) {
            hit_world = func_003D3CB0(&prev_pos, &next_pos, 0, data->skip_moby, (int)&hit_info) != 0;
        }
    }
     
    if (hit_world) {
        data->flags |= 8;
    } else {
        *(u128_t *)&particle->pos = *(u128_t *)&next_pos;
    }
    if (data->flags & 8) {
        data->h16++;
        particle->fC -= 18064.002f;
        if (particle->fC <= 0.0f) {
            func_003CD250((Obj *)particle);
            return;
        }
    } else {
        particle->fC += 14432.001f;
    }
    f = (f32)data->h14 / 18.0f * 0.0044468753f + 0.08f;
    if (f < 0.0f) {
        f = 0.0f;
    }
    if (0.08f < f) {
        f = 0.08f;
    }
    if (data->flags & 8) {
        f = f / ((f32)data->h16 / 7.0f + 1.0f);
    }
    particle->c4 = (particle->c4 & 0xFFFFFF) | ((s32)(f * 256.0f) << 24);
    data->z += 0.00020026679f;
    if (data->h14 >= 22 || (data->flags & 8)) {
        data->x *= 0.95f;
        data->y *= 0.95f;
    }
    flag_bits = data->flags;
    spin_direction = -1.0f;
    if (flag_bits & 1) {
        spin_direction = 1.0f;
    }
    if (flag_bits & 8) {
        data->z += 0.00020026679f;
        data->roll_turns += spin_direction * -0.012f / (f32)data->h16;
    } else {
        data->roll_turns += spin_direction * -0.012f;
    }
    if (1.0f < data->roll_turns) {
        data->roll_turns -= 1.0f;
    }
    if (data->roll_turns < 0.0f) {
        data->roll_turns += 1.0f;
    }
    particle->b8 = (s32)(data->roll_turns * 256.0f);
}
