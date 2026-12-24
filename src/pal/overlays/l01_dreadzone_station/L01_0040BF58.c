/* PAL version of func_L01_0040B498: frame counts for 50 Hz. */
#include "common.h"
#include "vu0.h"
#include "pal/object_callback.h"

typedef struct Moby Moby;
typedef struct Player Player;

typedef struct {
    u8 pad0[0x4C];
    s32 (*m4C)(Player *);
} PlayerVt;

struct Player {
    u8 pad0[0x14];
    PlayerVt *vt;
    u8 pad18[0x374];
    s32 f38C;
    u8 pad390[0x260];
    Moby *f5F0;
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
    u8 pad0[0x3C];
    s32 f3C;
    Player *f40;
    Moby *f44;
    Moby *f48;
} Vars;

struct Moby {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x34];
    u8 f55;
    u8 pad56[0x56];
    Vars *fAC;
};

extern u8 D_L01_002206F4;
extern u8 D_L01_002206FB;
extern PalObjectCallbackNode *D_L01_00222B9C;
extern void func_L01_0040A9F8(u8 *);
extern s32 func_00523B98(Player *, s32, s32, s32);
extern s32 func_L00_006CF328(Player *, s32);
extern void func_00474260(Moby *, s32, s32, s32, f32);
extern f32 *func_00476F70(Moby *);
extern s32 func_L00_006263E8(s32);
extern void func_0046D258(Moby *, s32, vu0_q *);
extern void func_L01_0040B9C0(vu0_q *, Player *);
extern s32 func_0054BCF0(void *, s32, s32);
extern void func_L01_0040AB18(Moby *, Player *, vu0_q);
extern void func_L01_0040B708(Moby *, Player *, vu0_q);
extern void func_L01_0040AEB8(Moby *);
extern void func_005179B0(Player *);
extern s32 func_00523BD8(Player *, s32, s32, u8 *);
extern void func_L01_0040BAE0(Moby *, Player *, u8 *, vu0_q);
extern void func_L01_0040B450(Moby *, Player *);
extern void func_00439550(s32, s32);
extern void func_L01_00591BD8(Moby *, s32, s32);
static inline u8 player_missing(Player *player) { if (!player) return 1; return 0; }

void func_L01_0040BF58(Moby *arg0) {
    u8 sp0[0x50];
    vu0_q sp50;
    Vars *s3 = arg0->fAC;
    Player *s1;
    s32 s5 = 0;
    s32 s0;

    u8 do_update = D_L01_002206F4;
    s1 = s3->f40;
    if (do_update != 0 && s1 != NULL && s1->f266D == 0 && func_00523B98(s1, 0, 1, 0) == 0 && func_L00_006CF328(s1, 0) == 0) {
        s5 = 1;
        D_L01_002206FB = s5;
    }

    if (arg0->f55 & 2) {
        func_00474260(arg0, 1, 2, 0, 0.0f);
    }

    s3->f44 = NULL;
    if (s1 != NULL && s5 == 0) {
        Moby *a0 = s1->f5F0;
        Vars *v = arg0->fAC;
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
        if (s1->f266D != 0 && s1->f2E20 > 0.0f &&
            s1->f25CC != 0x17 && s1->f25CC != 0x18 && s1->f25CC != 0x19 && s1->f25CC != 0x1A &&
            func_L00_006263E8(s1->vt->m4C(s1)) == 0) {
            vu0_q *pos = &sp50;
            struct { u8 value; } make_effect, flag;
            Moby *held;
            func_0046D258(arg0, 0, pos);
            make_effect.value = 0;
            func_L01_0040B9C0(pos, s1);
            flag.value = 0;
            held = s3->f44;
            if (s1->f25CC == 1 || s1->f25CC == 0x1D || s1->f2ECE != 0 || s1->f2ED0 != 0) {
                flag.value = 1;
            }
            if (flag.value == 0 && held == NULL && func_0054BCF0(s1->f26E4, 7, 3) != 0) {
                make_effect.value = 1;
            }
            if (make_effect.value != 0) {
                func_L01_0040AB18(arg0, s1, sp50);
            }
            func_L01_0040B708(arg0, s1, sp50);
        }
    }

    switch (arg0->f20) {
    default:
        goto check_draw;
    case 0:
        func_L01_0040AEB8(arg0);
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
    if (s5 != 0) {
        return;
    }

    s0 = func_00523BD8(s1, 0, 1, sp0);
    if (s0 == 8) {
        Moby *m = s3->f48;
        if (m != NULL && m->f20 != 0xFE && m->f20 != 0xFD) goto state4;
        func_L01_0040BAE0(arg0, s1, sp0, sp50);
        goto end_state;
    }
state4:
    if (s0 == 4) {
        func_L01_0040B450(arg0, s1);
    }
end_state:

    if (s0 != 8 || s1->f265A == 0) {
        Vars *v = arg0->fAC;
        if (v->f3C >= 0) {
            func_00439550(v->f3C, s1->f2F00);
            v->f3C = -1;
        }
    }
    func_L01_00591BD8(arg0, 1, -1);

check_draw:
    if (s1->f266D != 0) {
        func_00449A28(&D_L01_00222B9C, (PalObjectCallback)func_L01_0040A9F8, arg0);
    }
}
