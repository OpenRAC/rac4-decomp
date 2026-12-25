/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    f32 f18;
    s16 f1C;
    s16 f1E;
    u8 pad20[0x4];
    f32 f24;
    u8 pad28[0xC];
    s16 f34;
    u8 pad36[0xA];
    s32 f40;
    u8 pad44[0x8];
    s32 f4C;
    s32 f50;
} Blast;

typedef struct {
    u8 pad00[0x10];
    vu0_q f10;
    u8 pad20[0x8C];
    Blast *fAC;
    u8 padB0[0x10];
    vu0_q fC0;
} Moby;

typedef struct {
    u8 pad00[0x4];
    s32 f4;
    u8 pad08[0x2];
    u8 fA;
    u8 fB;
} SmokeData;

typedef struct {
    u8 pad00[0x9];
    u8 f9;
    s16 fA;
    u8 pad0C[0x14];
    SmokeData f20;
} Smoke;

s32 D_0021EE54 = 0;
extern s32 D_0021EE58;
extern void *D_00222BA4[2];
extern void *D_00222B9C[2];
extern vu0_q D_00230380[];
extern u8 D_00223220[8];
extern u8 D_L00_00222390[8];

void func_004EEDC8__pal(vu0_q *, vu0_q *, s32);
void func_L01_00405040(Blast *);
f32 func_00454328(f32, f32);
s32 func_00453D20(s16 *);
s32 func_00453CE8(s32 *);
void func_0046C6B0(void *);
void func_00449A28(void *, void (*)(void *), void *);
void func_L01_00403218(void *);
s32 func_00472E70(s32, s32);
void func_00473078(vu0_q *, f32, f32);
void func_L01_005D2EA0(vu0_q *, vu0_q *, s32, f32);
f32 func_00454208(f32, f32);
f32 func_00472F10(f32, f32);
f32 func_00472EB8(f32, f32);
void func_L01_005D7178(f32, f32, vu0_q *, vu0_q *, s32, u32, u32, s32, s32, f32, f32);
f32 func_00472F70(void);
vu0_q func_004FF8C0(void *, f32, f32, f32);
vu0_q func_L00_005EEBD0(f32, f32);
void func_L01_0063FCB8(vu0_q *, vu0_q *, vu0_q *, s32);
s32 func_00472E40(s32);
Smoke *func_00492E68(vu0_q *, f32, f32, f32, f32, s32, void *, u32, s32);



static __inline__ f32 yaw_to(vu0_q from, vu0_q to) {
    return func_00454208(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

/* Every frame of the big blast: turns its six angles, counts its timers and queues its drawing, and removes it when they are
 * over. It throws streaks in the first frames, a glow trail behind it, and puffs of smoke along the ground when it is close
 * above. direction is read before it is set, as on the disc: only its w is left. */
void func_L01_00401D80(Moby *moby) {
    Blast *blast = moby->fAC;
    vu0_q streak, direction, velocity, place, smoke, step;
    f32 pair[2];
    s32 n, vf15;

    func_004EEDC8__pal(&moby->f10, &moby->f10, 0);
    func_L01_00405040(blast);
    blast->f0 = func_00454328(blast->f0, 0.05235988f);
    blast->f4 = func_00454328(blast->f4, 0.0034906585f);
    blast->f8 = func_00454328(blast->f8, 0.004363323f);
    blast->fC = func_00454328(blast->fC, -0.004363323f);
    blast->f10 = func_00454328(blast->f10, 0.006981317f);
    blast->f14 = func_00454328(blast->f14, -0.006981317f);
    func_00453D20(&blast->f1E);
    func_00453D20(&blast->f34);
    func_00453CE8(&blast->f40);
    if (func_00453D20(&blast->f1C) != 0) {
        if (blast->f1E == 0) {
            if (blast->f4C == 0) func_0046C6B0(moby);
            return;
        }
    }
    if (blast->f50 < 4) {
        if (D_0021EE54 != 0 || D_0021EE58 != 0) {
            func_00449A28(D_00222BA4, func_L01_00403218, moby);
        } else {
            func_00449A28(D_00222B9C, func_L01_00403218, moby);
        }
    }

    if (blast->f1E >= 0x2D) {
        f32 yaw;
        s32 streaks = 20;
        s32 j;
        s32 k;

        switch (blast->f50) {
        case 2:
            streaks = 10;
            break;
        case 3:
            streaks = 5;
            break;
        case 4:
            streaks = 2;
            break;
        }
        for (j = 0; j < streaks; j++) {
            s32 life = (func_00472E70(0x14, 0x28) * 5 + 2) / 6;

            func_00473078(&streak, 0.32000002f, 0.64000005f);
            func_L01_005D2EA0(&moby->f10, &streak, life, 0.00584f);
        }
        yaw = yaw_to(moby->f10, D_00230380[0]);
        for (k = 0; k < 2; k++) {
            f32 angle = func_00454328(yaw, func_00472F10(0.0f, 2.268928f));
            f32 speed = func_00472EB8(18.0f, 27.0f) * 0.020000001f;
            f32 lift, size;
            s32 life;

            vu0_sin_cos(angle, pair, vf15);
            direction = vu0_set_xyz(direction, vu0_join(vu0_quad_floats(pair[1] * speed, pair[0] * speed), vu0_pair_const_q(0, 0)));
            lift = func_00472EB8(0.0f, 14.0f) * 0.020000001f;
            direction = vu0_set_z(direction, vu0_float_x(lift));
            size = func_00472EB8(0.8f, 1.2f);
            life = (func_00472E70(0x19, 0x23) * 5 + 2) / 6;
            func_L01_005D7178(0.04f, size, &moby->f10, &direction, 0x19, 0x3F8080FF, 0x8080FF, life, 0, 2.7f, 2.5f);
        }
    }

    if (blast->f50 < 3 && (u16)(blast->f1E - 11) < 0x16) {
        f32 pitch, turn, force;
        vu0_q behind;

        pitch = func_00472EB8(-0.9599311f, -1.3962634f);
        turn = func_00472F70();
        force = func_00472EB8(0.0f, 0.5f);
        velocity = func_004FF8C0(D_00223220, force * 0.020000001f, turn, pitch);
        behind = vu0_add_xyz(moby->f10, vu0_scale_xyz(moby->fC0, vu0_const_x(0xBEE66666)));
        place = vu0_add_xyz(behind, func_L00_005EEBD0(0.0f, 0.25f));
        func_L01_0063FCB8(&velocity, &velocity, &place, 0);
    }

    {
        f32 limit = ((f32)blast->f1E * blast->f24 * -3.0f + 4.0f) * 1.5f;
        f32 ground = blast->f18;
        f32 height = vu0_lane_z(moby->f10) - ground;

        if (0.0f < height && height < limit && blast->f1E >= 0x16) {
            f32 part = height / limit;
            f32 count, reach;
            s32 i;
            vu0_q xy, zw, up, side, base;

            xy = vu0_pair_const_q(0, 0);
            zw = vu0_pair_const_q(0x3F800000, 0x3F800000);
            up = vu0_join(xy, zw);
            n = (s32)((1.0f - part) * 30.0f);
            reach = part * -0.65f + 0.75f;
            if (!(0 < n)) n = 1;
            side = vu0_cross_xyz(up, moby->fC0, up);
            side = vu0_resize_at(&side, limit * reach);
            count = (f32)n;
            base = vu0_set_z(moby->f10, vu0_float_x(ground + 0.25f));
            smoke = vu0_add_xyz(base, side);
            step = vu0_sub_xyz(vu0_sub_xyz(base, side), smoke);
            step = vu0_scale_xyz(step, vu0_float_x(1.0f / count));
            switch (*(s32 *)((u8 *)blast + 0x50)) {
            case 2:
                n = (s32)(count * 0.6f);
                break;
            case 3:
                n = (s32)(count * 0.3f);
                break;
            case 4:
                n = (s32)(count * 0.1f);
                break;
            }
            for (i = 0; i < n; i++) {
                s32 turn = func_00472E40(0x10);
                f32 size;
                Smoke *puff;

                if (func_00472E40(2) != 0) turn = -turn;
                size = func_00472EB8(0.2f, 1.5f) * 210000.0f;
                puff = func_00492E68(&smoke, 0.3f, 1.0f, 0.9f, size, turn, D_L00_00222390, 0x7F204080, 1);
                smoke = vu0_add_xyz(smoke, step);
                if (puff != 0) {
                    SmokeData *data;

                    puff->fA = (func_00472E70(8, 0x19) * 5 + 2) / 6;
                    puff->f9 = 0x44;
                    data = &puff->f20;
                    data->f4 = 2;
                    data->fA = func_00472E70(0x50, 0x7F);
                    data->fB = puff->fA;
                }
            }
        }
    }
}
