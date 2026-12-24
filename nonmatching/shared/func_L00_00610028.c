/* Not matching yet: SIZE ours 1700 / disc 1752 (tools/try_func.py func_L00_00610028 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "vu0.h"
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) vu0_v4;
extern s32 func_00382468(s32);
extern s32 func_0038CB00(u8 *);
extern void func_003CD250(u8 *);
extern f32 func_003824E0(f32, f32);
extern f32 func_003824E0(f32 low, f32 high);
extern u8 *D_00276748[];
extern void func_0038CE20(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, s32, void *);
typedef int Q_00469C18 __attribute__((mode(TI)));
extern u8 *func_L00_0060FEB8(Q_00469C18 *position, Q_00469C18 *velocity, u8 flags, s32 skip_moby);
typedef struct { vu0_v4 velocity; f32 spin_phase; s16 age; s16 settled_frames; u8 flags; u8 scale; u8 pad1A[2]; s32 skip_moby; } Motion_00469D88;
typedef struct { u8 pad0[2]; u8 texture; u8 pad3; u32 rgba; u8 spin; u8 pad9; s16 life; f32 size; vu0_v4 pos; Motion_00469D88 motion; } FadingSmokeParticle;
typedef struct { vu0_v4 v; s32 x10; s32 x14; s32 x18; f32 x1C; s32 x20; } Coll_00469D88;
extern u8 *func_L00_0060FEB8(vu0_q *, vu0_q *, u8, s32);

void func_L00_00610028(FadingSmokeParticle *particle)
{
    Motion_00469D88 *vars = &particle->motion;
    vu0_v4 next_position, prev_position;
    Coll_00469D88 c;
    FadingSmokeParticle *child;
    f32 spread, neg_spread, alpha, s, lo, hi, spin_direction;
    s32 hit;
    u8 flags;
    u8 *textures;

    if (particle->life != 0 && func_0038CB00((u8 *)&particle->life)) {
        vars->flags |= 0x88;
        spread = particle->size / 0.199928284f;
        particle->size *= 900300.812f;
        func_0038CE20(&next_position, vars, func_003824E0(0.796875f, 0.500781238f));
        neg_spread = -spread;
        prev_position.x = particle->pos.x + func_003824E0(neg_spread, spread);
        prev_position.y = particle->pos.y + func_003824E0(neg_spread, spread);
        prev_position.z = particle->pos.z + func_003824E0(neg_spread, spread);
        next_position.x += func_003824E0(-vars->velocity.x * 0.702343762f, vars->velocity.x * 0.702343762f);
        next_position.y += func_003824E0(-vars->velocity.y * 0.702343762f, vars->velocity.y * 0.702343762f);
        next_position.z += func_003824E0(-vars->velocity.z * 0.702343762f, 0.0f);
        child = (FadingSmokeParticle *)func_L00_0060FEB8((vu0_q *)&prev_position, (vu0_q *)&next_position, (vars->flags & 0x10) | 0x88, vars->skip_moby);
        if (child) {
            child->life = 2;
            child->size = particle->size;
        }
        func_0038CE20(vars, vars, func_003824E0(0.796875f, 0.500781238f));
        vars->velocity.x += func_003824E0(-vars->velocity.x * 0.702343762f, vars->velocity.x * 0.702343762f);
        vars->velocity.y += func_003824E0(-vars->velocity.y * 0.702343762f, vars->velocity.y * 0.702343762f);
        vars->velocity.z += func_003824E0(-vars->velocity.z * 0.702343762f, 0.0f);
        particle->pos.x += func_003824E0(neg_spread, spread);
        particle->pos.y += func_003824E0(neg_spread, spread);
        particle->pos.z += func_003824E0(neg_spread, spread);
    }
    hit = 0;
    textures = D_00276748[0];
    { s32 frame = particle->texture - textures[0];
    particle->texture = textures[(particle->life + vars->settled_frames + frame) & 7]; }
    vec_add_ab(&next_position, &particle->pos, vars);
    if (vars->age > 2) {
        vec_sub_ab(&prev_position, &particle->pos, vars);
    } else {
        prev_position = particle->pos;
    }
    func_0038CE20(&c, &c, 0.01f);
    flags = vars->flags;
    if (flags & 8) {
        if (!(particle->rgba & 0xFF000000)) goto kill;
        vars->flags = flags | 8;
        if (!func_00382468(3) && !(vars->flags & 0x10)) hit = func_003D3CB0(&prev_position, &next_position, 0, vars->skip_moby, 0) != 0;
    } else {
        c.x10 = vars->skip_moby;
        c.x1C = 1.0f;
        c.v = vars->velocity;
        c.x14 = 1;
        c.x20 = 1;
        if (!func_00382468(3) && !(vars->flags & 0x10)) hit = func_003D3CB0(&prev_position, &next_position, 0, vars->skip_moby, &c) != 0;
    }
    if (hit) vars->flags |= 8;
    else particle->pos = next_position;
    if (vars->flags & 8) {
        vars->settled_frames++;
        particle->size -= 18064.002f;
        if (particle->size <= 0.0f) {
        kill:
            func_003CD250((u8 *)particle);
            return;
        }
    } else {
        particle->size += 14432.001f;
    }
    alpha = (f32)vars->age / 18.0f * 0.0044468753f + 0.08f;
    if (alpha < 0.0f) alpha = 0.0f;
    if (0.08f < alpha) alpha = 0.08f;
    if (vars->flags & 8) alpha /= (f32)vars->settled_frames / 7.0f + 1.0f;
    particle->rgba = (particle->rgba & 0xFFFFFF) | ((s32)(alpha * 256.0f) << 24);
    vars->velocity.z += 0.0080409972f;
    if (vars->age > 21 || (vars->flags & 8)) {
        vars->velocity.x *= 0.95f;
        vars->velocity.y *= 0.95f;
    }
    { u8 flags_now = vars->flags;
    spin_direction = -1.0f;
    if (flags_now & 1) spin_direction = 1.0f;
    if (flags_now & 8) {
        vars->velocity.z += 0.0080409972f;
        vars->spin_phase += spin_direction * -0.012f / (f32)vars->settled_frames;
    } else {
        vars->spin_phase += spin_direction * -0.012f;
    } }
    if (1.0f < vars->spin_phase) vars->spin_phase -= 1.0f;
    if (vars->spin_phase < 0.0f) vars->spin_phase += 1.0f;
    particle->spin = (s32)(vars->spin_phase * 256.0f);
}
