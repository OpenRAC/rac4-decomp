/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
typedef struct PalObjectCallbackNode PalObjectCallbackNode;
typedef void (*PalObjectCallback)(void *object);
void func_00449A28(PalObjectCallbackNode **head, PalObjectCallback callback, void *object);
typedef struct Moby40B498 Moby40B498;
typedef struct Player40B498 Player40B498;
typedef struct {
    u8 pad0[0x4C];
    s32 (*m4C)(Player40B498 *);
} PlayerVt40B498;
struct Player40B498 {
    u8 pad0[0x14];
    PlayerVt40B498 *vt;
    u8 pad18[8];
    vu0_q f20;
    u8 pad30[0x70];
    vu0_q fA0;
    u8 padB0[0x2DC];
    s32 f38C;
    u8 pad390[0x260];
    Moby40B498 *f5F0;
    u8 pad5F4[0x1FD8];
    s32 f25CC;
    u8 pad25D0[0x8A];
    u8 f265A;
    u8 pad265B[0x12];
    u8 f266D;
    u8 pad266E[0x76];
    void *f26E4;
    u8 pad26E8[0x738];
    f32 f2E20;
    u8 pad2E24[0xAA];
    u8 f2ECE;
    u8 pad2ECF;
    u8 f2ED0;
    u8 pad2ED1[0x2F];
    s32 f2F00;
};
typedef struct {
    u8 pad0[0x38];
    s32 f38;
    u8 pad3C[4];
    Player40B498 *f40;
    Moby40B498 *f44;
    u8 pad48[6];
    u8 f4E;
} Vars40B498;
struct Moby40B498 {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x34];
    u8 f55;
    u8 pad56[0x56];
    Vars40B498 *fAC;
};
extern PalObjectCallbackNode *D_00222B9C;
extern void func_L01_0046F418(u8 *);
extern void func_00474260(Moby40B498 *, s32, s32, s32, f32);
extern f32 *func_00476F70(Moby40B498 *);
extern s32 func_L00_006263E8(s32);
extern s32 func_L01_00640820(vu0_q, vu0_q, void *, void *);
extern void func_0046D258(Moby40B498 *, s32, vu0_q *);
extern void func_L01_0046F540(Moby40B498 *, Player40B498 *, vu0_q);
extern void func_L01_0046F720(Moby40B498 *);
extern void func_005179B0(Player40B498 *);
extern s32 func_00523BD8(Player40B498 *, s32, s32, u8 *);
extern void func_L01_0046F7A0(Moby40B498 *, Player40B498 *, u8 *, vu0_q);
extern void func_L01_0046FC30(Moby40B498 *, Player40B498 *);
extern void func_00439550(s32, s32);
extern void func_00474368(Moby40B498 *, s32, s32);
static __inline__ s32 below(f32 a, f32 b) {
    s32 r = 1;
    if (!(a < b))
        r = 0;
    return (u8)r;
}
static inline u8 player_missing(Player40B498 *player) { if (!player) return 1; return 0; }

/* Updates a held object: its owner, where it sits and the effect it plays. */
void func_L01_0046FC78(Moby40B498 *arg0) {
    u8 sp0[0x50];
    vu0_q sp50;
    Vars40B498 *s3 = arg0->fAC;
    Player40B498 *s1;
    s32 s0;

    s1 = s3->f40;
    if (arg0->f55 & 2) {
        func_00474260(arg0, 1, 2, 0, 0.0f);
    }

    s3->f44 = NULL;
    if (s1 != NULL) {
        Moby40B498 *a0 = s1->f5F0;
        Vars40B498 *v = arg0->fAC;
        if (a0 != NULL) {
            u8 kind = a0->f20;
            if (kind == 0xFE) goto held_check;
            if (kind == 0xFD) goto held_check;
            {
                f32 *health = func_00476F70(a0);
                if (health != NULL && *health > 0.0f) {
                    v->f44 = s1->f5F0;
                }
            }
        }
held_check:
        s3->f4E = func_L01_00640820(sp50, s3->f40->f20, arg0, s3->f40);
        if (s1->f266D != 0 && s1->f2E20 > 0.0f &&
            s1->f25CC != 0x17 && s1->f25CC != 0x18 && s1->f25CC != 0x19 && s1->f25CC != 0x1A &&
            func_L00_006263E8(s1->vt->m4C(s1)) == 0) {
            f32 height;
            func_0046D258(arg0, 0, &sp50);
            height = vu0_lane_z(s1->fA0) + 0.2f;
            if (below(vec_z(sp50), height)) {
                sp50 = vu0_set_z(sp50, vu0_float_x(height));
            }
            if (s3->f4E == 0) {
                func_L01_0046F540(arg0, s1, sp50);
            }
        }
    }

    switch (arg0->f20) {
    default:
        goto check_draw;
    case 0:
        func_L01_0046F720(arg0);
        s1 = s3->f40;
        break;
    case 1:
        break;
    }

    if ((u8)player_missing(s1) != 0) {
        return;
    }
    if (s1->f38C >= 0x12) {
        func_005179B0(s1);
    }

    s0 = func_00523BD8(s1, 0, 1, sp0);
    if (s0 == 8) {
        func_L01_0046F7A0(arg0, s1, sp0, sp50);
    } else if (s0 == 4) {
        func_L01_0046FC30(arg0, s1);
    }

    if (s0 != 8 || s1->f265A == 0) {
        Vars40B498 *v = arg0->fAC;
        if (v->f38 >= 0) {
            func_00439550(v->f38, s1->f2F00);
            v->f38 = -1;
        }
    }
    func_00474368(arg0, 1, -1);

check_draw:
    if (s1->f266D != 0) {
        func_00449A28(&D_00222B9C, (PalObjectCallback)func_L01_0046F418, arg0);
    }
}
