/* cflags: @divpad -fno-opt-stack -fno-gcse -fno-strict-aliasing -mvu0-use-vf0-vf5 */
/* PAL near miss. SIZE ours 3384 / disc 3380.
 * Check: python3 tools/check_func.py --version pal func_L01_0059B2A0 nonmatching/pal/shared/func_L01_0059B2A0.c --diff */
/* Not matching yet: SIZE ours 3384 / disc 3380 (tools/try_func.py func_L01_0059B2A0 --diff). Not part of the build. */
#include "common.h"
#include "vu0.h"

typedef struct { s32 v[6]; } ColourTable;
typedef struct {
    vu0_q v0;
    u8 pad10[8];
    u8 f18;
    u8 f19;
    u16 f1A;
    u8 pad1C[4];
} DamageEvent;
typedef struct {
    u8 pad0[0x20];
    f32 f20;
    u8 pad24[4];
    s32 f28;
    s32 f2C;
} CameraShake;
typedef struct {
    u8 pad0[0x20];
    f32 f20;
    f32 f24;
    f32 f28;
    u8 pad2C[0x24];
} LightTemplate;
typedef struct {
    u8 pad0[0x1C];
    s32 f1C;
    vu0_q pos;
    u8 pad30[0x24];
    s32 f54;
} SoundInst;

extern f32 D_L00_002223C8;
extern f32 D_002213EC;
extern s32 D_00172174;
extern vu0_q D_L00_0022CAC0;
extern s32 D_00223220;
extern ColourTable D_003D0E20;
extern ColourTable D_003D0E38;
extern CameraShake D_00230380;
extern LightTemplate D_L01_003B7C60;
extern LightTemplate D_L01_003B7CB0;

extern void func_L01_00596FA8(void *, u8 *, s32, f32);
extern void func_L00_005A81B0(vu0_q *, s32, u8 *, DamageEvent *, f32);
extern f32 func_00472EB8(f32, f32);
extern f32 func_00472F70(void);
extern s32 func_00472E40(s32);
extern s32 func_00472E70(s32, s32);
extern vu0_q func_004FF8C0(void *, f32, f32, f32);
extern s32 func_00476DF8(s32, s32);
extern void func_00492AC8(vu0_q *, vu0_q *, s32, s32, f32, s32, s32, s32, s32, s32);
extern void func_004927B8(vu0_q *, vu0_q *, s32, s32, f32, s32, s32, f32, s32, s32);
extern void func_L01_005C5AD8(vu0_q *, vu0_q *, s32, s32, s32, f32);
extern vu0_q func_004FF0F0(vu0_q, f32);
extern void func_00414308(vu0_q *, vu0_q *, s32, s32, s32, s32);
extern void func_00414128(u8 *, vu0_q *, vu0_q *, f32, s32, u8, u8, u8, u8);
extern s32 func_004544C8(vu0_q *, f32);
extern s16 func_004E2EF0(s32, s32, u8 *);
extern SoundInst *func_004546C8(s16);
extern void func_004149F0(LightTemplate *, vu0_q *, s32, vu0_q *);

/* v scaled to a length; a zero vector stays zero. */
static __inline__ vu0_q resize(vu0_q v, f32 length) {
    vu0_q r, product, weight, sum, scale;
    vu0_q saved[2];
    s32 bits;

    weight = vu0_ones();
    scale = vu0_move_x(length);
    r = vu0_copy(v);
    product = vu0_square(r);
    __asm__("vadday.x ACC, %1, %1y" : "=m"(saved[1]) : "j"(product));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(product), "m"(saved[1]));
    __asm__("qmfc2.ni %0, %2\n\tvrsqrt Q, %1x, %2x" : "=r"(bits) : "j"(scale), "j"(sum));
    saved[0] = sum;
    if (bits) {
        __asm__("vwaitq\n\tvmove.xyzw %0, %1\n\tvmulq.xyz %0, %0, Q" : "+j"(r) : "j"(v));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(r));
    }
    return r;
}

static __inline__ f32 length3(vu0_q v, vu0_q weight) {
    vu0_q saved[2];
    saved[1] = vu0_sqrt_x(&saved[0], vu0_reduce_xyz(vu0_square(v), weight));
    return vu0_read_x(saved[1]);
}

/* Spawns an explosion at pos (or at the moby): area damage, sparks, debris, puffs, particles,
   domes, a camera shake, a sound and a light. */
void func_L01_0059B2A0(u8 *moby, s32 a1, vu0_q *pos, s32 spark_count, s32 puff_count, s32 particle_count, s32 sound_id, s32 camera_effect,
                       s32 debris_count, s32 reduced, u8 colour_swap, s32 damage_flags, f32 damage_radius, f32 damage, f32 dome_size, f32 white_dome_size,
                       f32 inner_dome_min_distance, f32 scale, f32 light_size) {
    vu0_q zero;
    vu0_q d;
    vu0_q ones;
    f32 camera_distance;
    f32 fade;
    f32 smokeF;
    f32 load;
    s32 n;
    s32 i;

    load = D_002213EC + D_L00_002223C8;
    zero = vu0_pack(vu0_xy_zero(), vu0_pair(vu0_word(scale * 0.13333334f), 0));
    if (reduced == -1) {
        if (1.7f < load) {
            reduced = 1;
        }
    }
    if (!(D_00172174 < 3)) {
        reduced = 1;
    }
    if (pos == 0) {
        if (moby == 0) {
            return;
        }
        pos = (vu0_q *)(moby + 0x10);
    }

    if (0.0f < damage_radius) {
        {
        DamageEvent ev;
        func_L01_00596FA8(&ev, moby, damage_flags, damage);
        ev.f18 = 2;
        ev.f19 = 1;
        ev.f1A = *(u16 *)(moby + 0xBC);
        func_L00_005A81B0(pos, 0x1000, moby, &ev, damage_radius);
        }
    }

    ones = vu0_ones();
    smokeF = puff_count;
    if (spark_count > 0) {
      do {
        vu0_q vel;
        f32 a, b, c;
        s32 c0, c1, life;
        spark_count--;
        a = func_00472EB8(0.2617994f, 1.3962634f);
        b = func_00472F70();
        c = func_00472EB8(7.0f, 10.5f) * 0.016666668f;
        vel = func_004FF8C0(&D_00223220, scale * c, b, a);
        vel = vu0_add_z(vel, vu0_const_x(0x3D4CCCCE));
        c0 = func_00476DF8(0x4F007FFF, colour_swap);
        c1 = func_00476DF8(0x1F00007F, colour_swap);
        life = func_00472E70(0x3C, 0x78) - reduced * 10;
        func_00492AC8(pos, &vel, c0, c1, scale * 40000.0f, life, 1, -1, -1, 0);
      } while (spark_count != 0);
    }

    d = vu0_sub_xyz(D_L00_0022CAC0, *pos);
    camera_distance = length3(d, ones);

    if (debris_count != 0) {
        vu0_q v;
        vu0_q rnd;
        f32 rx, ry, rz;
        s32 j;
        rx = func_00472EB8(-1.0f, 1.0f);
        ry = func_00472EB8(-1.0f, 1.0f);
        rz = func_00472EB8(-1.0f, 1.0f);
        v = vu0_pack(vu0_pair(vu0_word(rx), vu0_word(ry)), vu0_pair(vu0_word(rz), 0));
        if (camera_distance < 14.0f) {
            d = vu0_add_z(d, vu0_float_x(camera_distance * 0.5f));
            v = resize(v, camera_distance / 5.0f * 0.016666668f);
            d = resize(d, (camera_distance + camera_distance) * 0.016666668f);
            v = vu0_add_xyz(v, d);
            v = func_004FF0F0(v, 0.16666667f);
            func_00414308(pos, &v, func_00472E70(0x3C, 0x5A), 0, 0, 0);
        }
        debris_count--;
        for (j = 0; j < debris_count; j++) {
            f32 a, b, c;
            s32 k;
            k = 1;
            a = func_00472EB8(0.2617994f, 1.3089969f);
            b = func_00472F70();
            c = func_00472EB8(7.0f, 10.5f) * 0.016666668f;
            rnd = func_004FF8C0(&D_00223220, scale * c, b, a);
            rnd = vu0_add_z(rnd, vu0_const_x(0x3D088889));
            if (j % 3 != 0) {
                k = 0;
            }
            func_00414308(pos, &rnd, func_00472E70(0x3C, 0x5A), k, 0, 0);
        }
    }

    n = puff_count;
    if (camera_distance < smokeF + smokeF) {
        n = (s32)camera_distance / 2;
    }
    fade = 0.0f;
    if (camera_distance < 7.0f) {
        fade = 7.0f - camera_distance;
    }
    for (i = 0; i < n; i++) {
        ColourTable tabA;
        ColourTable tabB;
        f32 a, b;
        s32 c0, c1, life, life2;
        b = scale * 400000.0f;
        a = func_00472EB8(8.0f, 10.0f) * 0.016666668f;
        tabA = D_003D0E20;
        tabB = D_003D0E38;
        a -= fade * 0.016666668f;
        c0 = func_00476DF8(tabA.v[func_00472E40(6)], colour_swap);
        a *= scale;
        c1 = func_00476DF8(tabB.v[func_00472E40(6)], colour_swap);
        life = func_00472E70(0xF, 0x14) - reduced * 3;
        func_004927B8(pos, &zero, c0, c1, b, life, func_00472E70(0x1E, 0x2D) - reduced * 5, a, 0, 0);
        life2 = func_00472E70(5, 0xA) - reduced * 2;
        func_004927B8(pos, &zero, 0x7FFFFFFF, 0xFFFFFF, b, life2, func_00472E70(0xF, 0x14) - reduced * 3,
                      a * 0.5f, 0, 0);
    }

    for (i = 0; i < particle_count; i++) {
        ColourTable tabA;
        ColourTable tabB;
        vu0_q vel;
        f32 rx, ry, rz, c;
        s32 c0, c1, life;
        tabA = D_003D0E20;
        tabB = D_003D0E38;
        rx = func_00472EB8(-1.0f, 1.0f);
        ry = func_00472EB8(-1.0f, 1.0f);
        rz = func_00472EB8(-1.0f, 1.0f);
        vel = vu0_pack(vu0_pair(vu0_word(rx), vu0_word(ry)), vu0_pair(vu0_word(rz), 0));
        c = func_00472EB8(0.0f, 3.0f) * 0.016666668f;
        vel = resize(vel, scale * c);
        c0 = func_00476DF8(tabA.v[func_00472E40(6)], colour_swap);
        c1 = func_00476DF8(tabB.v[func_00472E40(6)], colour_swap);
        life = func_00472E70(0x1E, 0x2D) - reduced * 5;
        func_L01_005C5AD8(pos, &vel, c0, c1, life, 200000.0f);
    }

    if (moby != 0 && 0.0f < dome_size) {
        u8 r0 = 0x96;
        u8 g0 = 0x96;
        u8 b0 = 0x96;
        s32 r1 = 0x7F;
        s32 g1 = 0x7F;
        u8 b1 = 0;
        if (colour_swap != 0) {
            if (!(colour_swap & 4)) {
                r0 = 0x46;
                b0 = 0x46;
                r1 = 0x3C;
            } else {
                r0 = 0x23;
                g0 = 0;
                b0 = 0xFA;
                r1 = 0x20;
                g1 = 0;
                b1 = 0x64;
            }
        }
        if (D_L00_002223C8 < 0.95f && inner_dome_min_distance < camera_distance) {
            func_00414128(moby, pos, &zero, dome_size, 0x10, r0, g0, b0, 0x20);
            func_00414128(moby, pos, &zero, dome_size, 0x16, r1, g1, b1 + 0x50, 0x20);
        }
        func_00414128(moby, pos, &zero, dome_size, 0x1E, r1, g1, b1, 0x30);
    }
    if (moby != 0 && 0.0f < white_dome_size) {
        func_00414128(moby, pos, &zero, white_dome_size, 0x1B, 0xFF, 0xFF, 0xFF, 0x20);
    }

    if (camera_effect != 0) {
        vu0_q p;
        p = *pos;
        p = vu0_set_w(p, vu0_w_const(0x4000));
        if (func_004544C8(&p, 10.0f) != -1) {
            CameraShake *cam = &D_00230380;
            if (camera_distance < 20.0f) {
                cam->f20 = 0.4f - camera_distance * 0.0175f;
            } else {
                cam->f20 = 0.050000012f;
            }
            D_00230380.f28 = 0x19;
            D_00230380.f2C = 0;
        }
    }

    if (moby != 0 && sound_id != -1) {
        SoundInst *inst = func_004546C8(func_004E2EF0(sound_id, 0, moby));
        if (inst != 0) {
            inst->f1C = 0;
            inst->pos = *pos;
            inst->f54 = 0;
        }
    }

    if (light_size != 0.0f && reduced == 0) {
        vu0_q p;
        p = *pos;
        p = vu0_set_w(p, vu0_upper((u64)vu0_word(light_size) << 32));
        if (func_004544C8(&p, 100.0f) != -1) {
            if (0.0f < light_size) {
                D_L01_003B7C60.f20 = light_size;
                D_L01_003B7C60.f24 = light_size;
                D_L01_003B7C60.f28 = light_size;
            } else {
                D_L01_003B7C60.f20 = 15.0f;
                D_L01_003B7C60.f24 = 15.0f;
                D_L01_003B7C60.f28 = 15.0f;
            }
            if (colour_swap != 0) {
                func_004149F0(&D_L01_003B7CB0, pos, 0, 0);
            } else {
                func_004149F0(&D_L01_003B7C60, pos, 0, 0);
            }
        }
    }
}
