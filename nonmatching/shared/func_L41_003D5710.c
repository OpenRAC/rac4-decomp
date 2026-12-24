/* Not matching yet: BYTES 98/1056 (tools/try_func.py func_L41_003D5710 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf2 -ffast-math */
#include "common.h"
#include "vu0.h"

typedef struct Hit { u8 pad0[0x20]; u8 *w20; } Hit;
typedef struct Vt { u8 pad0[0x1C]; s32 (*f1C)(void *, s32); } Vt;
typedef struct Owner { u8 pad0[0x14]; Vt *vt; } Owner;
typedef struct Target { s32 w0; s32 w4; } Target;
typedef struct Slot { u8 pad0[0x3C]; u8 *owner; } Slot;

extern s32 D_0021DDB8;
extern s32 D_002204B0;
extern s32 D_00172378[];
extern vu0_q D_002225D0;
extern Slot D_0023F980[];

extern s32 func_00472560(s32);
extern s32 func_L01_004CA6B8(u8 *);
extern s32 func_L00_0051A970(u8 *);
extern s32 func_L41_003D6940(u8 *, s32);
extern void func_L01_00426DB0(u8 *, s32);
extern void func_L00_005AD688(u8 *, void *);
extern Hit *func_00474DD0(u8 *, s32, s32);
extern void func_00482888(u8 *, void *, Hit *);
extern Owner *func_00510EE0(void *);
extern void func_00477650(u8 *, void *);
extern s32 func_0047BDC0(vu0_q, f32, f32 *);
extern void func_0041B500(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void func_0047B320(u8 *, s32, vu0_q, f32, f32, f32, f32, u8, s32, f32, f32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern s32 func_004E1F90(s32, s32, u8 *);
extern s32 func_004E2338(s16, const vu0_q *);
extern void func_00473A88(u8 *, s32, s32);
extern s32 func_L01_004CA6E0(u8 *);
extern void func_L41_003D4E88(u8 *);

/* Turret think: now and then picks or re-checks a target, applies pending damage and explodes at zero health. */
s32 func_L41_003D5710(u8 *moby, s32 skip) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    s32 next;
    Hit *hit;
    f32 damage[4];
    s32 idx;
    Target *target = (Target *)(vars + 0x200);

    if (skip == 0) {
        if (target->w4 != 0) return 0;
        if (D_0021DDB8 > *(s32 *)(vars + 0x210) && (D_0021DDB8 & 7) == (((s32)moby >> 8) & 7)) {
            next = func_00472560(0xF) + 0x1E;
            *(s32 *)(vars + 0x210) = D_0021DDB8 + next;
            if (func_L01_004CA6B8(moby) == 0) {
                if (*(s32 *)(vars + 0x200) != D_002204B0) {
                    next = func_L00_0051A970(moby);
                    if (next != *(s32 *)(vars + 0x200)) func_L01_00426DB0(moby, next);
                } else {
                    next = func_L41_003D6940(moby, 0);
                    if (next != *(s32 *)(vars + 0x200)) func_L01_00426DB0(moby, next);
                }
            }
        }
        if (moby[0x20] == 0) return 0;
        func_L00_005AD688(moby, vars + 0x1F0);
        if (moby[0x2C] == 0xFF || ((Slot *)D_0023F980 + moby[0x2C])->owner != moby) hit = 0;
        else hit = func_00474DD0(moby, 0x800, 0);
        func_00482888(moby, damage, hit);
        if (hit == 0) return 0;
        if (hit->w20 != 0) {
            if (*(f32 *)(vars + 0x50) != 0.0f) {
                Owner *h = func_00510EE0(hit->w20);
                if (h != 0 && *(s32 *)(vars + 0x21C) != -2 && h->vt->f1C(h, *(s32 *)(vars + 0x21C)) == 0) {
                    f32 f = *(f32 *)(vars + 0x50) - damage[0];
                    *(f32 *)(vars + 0x50) = f > 0.0f ? f : 0.0f;
                    func_00477650(moby, vars + 0x1F0);
                }
            }
            if (hit->w20 != 0 && *(f32 *)(vars + 0x50) == 0.0f) {
                if (func_0047BDC0(vu0_set_w(*(vu0_q *)(moby + 0x10), vu0_w_const(0x4060)), (f32)moby[0x30], 0) != -1) {
                    vu0_q offset;
                    s16 sound;
                    func_0041B500(*(vu0_q *)(moby + 0x10), 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 1.0f, 0.0f, 0.0f, 2.0f,
                                  0, 1, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                                  0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, D_002225D0);
                    func_0047B320(moby, 0x7FF, D_002225D0, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, 0xB4, -1.0f, -1.0f, 0, 0, 0x23, 1.0f, 1.0f, 0, 3, 0, 0);
                    sound = func_004E1F90(5, 0, moby);
                    offset = vu0_pack(vu0_xy_zero(), vu0_zw_const(0x3F800000));
                    func_004E2338(sound, &offset);
                }
                func_00473A88(moby, 7, -1);
                *(s32 *)(vars + 0x240) = D_00172378[0];
                if (func_L01_004CA6E0(moby) == 0) func_L41_003D4E88(moby);
            }
        }
        moby[0x2C] = 0xFF;
    }
    return 0;
}
