/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

/* Numbers of the objects, places and players that take part, and what the lesson remembers. */
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24[3];
    s32 f30;
    u8 pad34[4];
    f32 f38;
    u8 f3C;
    u8 pad3D[0x42 - 0x3D];
    s16 f42;
    struct Moby *f44;
    struct Player *f48;
    u8 *f4C;
    s32 f50;
    s32 f54;
    s32 f58;
    s32 f5C;
    s32 f60;
    s32 f64;
} Vars;

typedef struct Moby {
    vu0_q f0;
    vu0_q f10;
    u8 f20;
    u8 pad21[0x34 - 0x21];
    u16 f34;
    u8 pad36[0x69 - 0x36];
    u8 f69;
    s16 f6A;
    u8 pad6C[0xAC - 0x6C];
    Vars *fAC;
    u8 padB0[0xBC - 0xB0];
    s16 fBC;
    u8 fBE;
    u8 padBF[0xF0 - 0xBF];
    vu0_q fF0;
} Moby;

typedef struct {
    u8 pad000[0x100];
    f32 f100;
    f32 f104;
    u8 pad108[0x551 - 0x108];
    u8 f551;
} Pad;

typedef struct Player {
    u8 pad0000[0xA0];
    vu0_q fA0;
    u8 pad00B0[0x1A60 - 0xB0];
    vu0_q f1A60;
    u8 pad1A70[0x26E4 - 0x1A70];
    void *f26E4;
    u8 pad26E8[0x2F00 - 0x26E8];
    Pad *f2F00;
    u8 pad2F04[0x2F10 - 0x2F04];
    s32 f2F10;
} Player;

/* A place in the level. */
typedef struct {
    u8 pad00[0x30];
    vu0_q f30;
    u8 pad40[0x70 - 0x40];
    vu0_q f70;
} Place;

/* Handlers registered for a class of object. */
typedef struct {
    s32 (*f0)(Moby *);
    s32 (*f4)(Moby *);
    s32 (*f8)(Moby *);
} Handler;

typedef struct {
    u16 count;
    u16 pad2;
    u32 f4;
    u32 f8;
} Stat;

extern u8 D_00171DB8[];
extern u8 D_00171E60[];
extern Stat D_001F1480[];
extern u32 D_0021DAF0;
extern s32 D_0021DE3C;
extern s32 D_0021DE98;
extern u8 D_0021DEA7;
extern s32 D_0021E8A4;
extern s32 D_0021E8A8;
extern s32 D_00222B9C[];
extern Moby *D_00222E14[1];
extern Place *D_00222EA0[1];
extern s32 D_0024AE20[];
extern s16 D_0024AE4C[];
extern Player *D_003660F8[];

extern void func_00449A28(void *, void (*)(Moby *), void *);
extern s32 func_00453CE8(s32 *);
extern s32 func_00453D20(s16 *);
extern f32 func_00454208(f32, f32);
extern f32 func_00454410(f32, f32);
extern s32 func_0045E168(s16, s16, s32);
extern s32 func_0045E1E0__pal(s16, s16, s32);
extern s32 func_0045E2D8(s16, s16, u32, s32);
extern void func_0046C6B0(void *);
extern Handler *func_0046DD08(s32, s32, s32);
extern s32 func_00472DF8(void *, s32, s32);
extern void func_00474368(Moby *, s32, s32);
extern s32 func_0047C378(vu0_q, s32);
extern void func_004E2938(s32, void *);
extern s32 func_004E3078(s32, s32, void *, void *, s32);
extern Player *func_00511CC0(s32);
extern void func_00520F80(Player *, void *, void *, s32, s32, s32, s32, s32);
extern s32 func_0054B7F8(void *, s32, s32);
extern s32 func_0054BA08(void *, s32, s32, s32);
extern s32 func_L00_005CABB0(s16, s16, u32, s32);
extern void func_L00_00621708(void *, s32, s32);
extern void func_L00_0062C7A0(s32, s32, s32);
extern s32 func_L01_00456138(Moby *);
extern void func_L01_004561B8(Moby *);
extern void func_L01_004562E8(Moby *, s32, s32, s32);
extern void func_L01_00456410(Moby *);
extern void func_L01_00456848(Moby *);
extern void func_L01_00456868(Moby *);
extern s32 func_L01_004569F0(Moby *, s32);
extern void func_L01_00456FC8(Moby *);
extern void func_L01_00458020(Moby *);
extern void func_L01_00458058(Moby *);
extern s32 func_L01_004580B8(Moby *);
extern s32 func_L01_00458120(Player *, Moby *, s32);
extern void func_L01_004581D8(Moby *, s32);
extern void func_L01_00572880(s16, s32);
extern s32 func_L01_005DCBD0(s32);
extern s32 func_L01_0062B6C0(s32, Moby *);

/* The length of a vector in the plane. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* Sets a flag; says whether it was clear before. */
static __inline__ s32 claim(u8 *flags, s32 mask) {
    if (!(*flags & mask)) {
        *flags |= mask;
        return 1;
    }
    return 0;
}

/* Sets the first flag; says whether it was clear before. */
static __inline__ s32 claim_first(u8 *flags) {
    if ((*flags ^ 1) & 1) {
        *flags |= 1;
        return 1;
    }
    return 0;
}

/* The object with a number, if there is one. */
static __inline__ Moby *object(s32 n) {
    return n != -1 ? D_00222E14[0] + n : NULL;
}

/* Says whether the object this one waits for has not come as far yet. */
#define IS_AHEAD(moby, vars) ((vars)->f4 != -1 && D_00222E14[0][(vars)->f4].f20 < (moby)->f20)

/* Has a handler called with an object. */
static __inline__ void call_later(void (*handler)(Moby *), Moby *moby) {
    func_00449A28(D_00222B9C, handler, moby);
}

/* Says whether no voice is speaking. */
#define IS_QUIET() (D_0024AE20[0] != 1 && D_0024AE4C[0] <= 0)

/* Notes the time of an event. */
static __inline__ void stamp(Stat *stat) {
    u32 now = D_0021DAF0;

    if (stat->f4 < now) {
        stat->f4 = now;
    }
}

/* Counts an event and notes its time. */
static __inline__ void record(s32 idx) {
    Stat *stat = &D_001F1480[idx];

    if (stat->count <= 0xFFFE) {
        stat->count++;
    }
    stamp(stat);
    stat->f8 = stat->f8 | (1 << ((D_0021DE98 - 1) % 20)) | 0x80000000;
}

/* Forgets an event. */
static __inline__ void forget(s32 idx) {
    D_001F1480[idx].count = 0;
    D_001F1480[idx].f4 = 0;
}

/* Counts the skip key and repeats the hint about it after a minute. */
static __inline__ void hint(void) {
    if (func_L01_005DCBD0(0) & 8) {
        record(0x668);
    }
    if (D_001F1480[0x668].f4 == 0) {
        u32 now = D_0021DAF0;

        if (D_001F1480[0x668].f4 < now) {
            D_001F1480[0x668].f4 = now;
        }
    } else if (D_0021DAF0 - D_001F1480[0x668].f4 > 0xBB8) {
        func_0045E168(0x2F92, 0x668, 2);
    }
}

/* Runs a lesson step by step: messages, targets to look at and to destroy, and a last fight. */
void func_L01_00454C98(Moby *moby) {
    Vars *vars = moby->fAC;

    if (func_L01_00456138(moby)) {
        return;
    }
    if (vars->f4C != NULL) {
        vars->f48->f2F00->f551 = vars->f4C[0x551];
    }
    switch (moby->f69) {
    case 0:
        if (vars->f0 != 0 && (D_0021E8A4 != 0 || D_0021E8A8 != 1)) {
            func_0046C6B0(moby);
            return;
        }
        if (claim(&moby->fBE, 2)) {
            break;
        }
        if (vars->f8 != -1) {
            Handler *handler = func_0046DD08(0xF6E, 0x14, 8);

            if (handler != NULL && handler->f4 != NULL && !handler->f4(D_00222E14[0] + vars->f8)) {
                break;
            }
        }
        {
            Player *player;
            s32 i;

            for (i = 0, player = D_003660F8[0]; i < 10; player = D_003660F8[++i]) {
                if (player != NULL && i == vars->f0) {
                    if ((((D_0021DEA7 >> i) ^ 1) & 1) || vars->f10 == -1) {
                        vars->f3C = i;
                        vars->f48 = player;
                        func_00520F80(player, &D_00222EA0[0][vars->fC].f30, &D_00222EA0[0][vars->fC].f70, -1, 1, 1, 0, 1);
                        func_L01_004561B8(moby);
                        func_L00_0062C7A0(0, 0x18, 0);
                        func_L00_0062C7A0(1, 0x18, 0);
                        if (D_00171DB8[0xA8] == 0 || D_00171DB8[0xA9] == 0) {
                            func_00474368(moby, 0xD, 4);
                        } else {
                            func_00474368(moby, 2, 1);
                        }
                    } else {
                        func_L00_0062C7A0(0, 8, 0);
                        func_L00_0062C7A0(1, 8, 0);
                        func_00520F80(player, &D_00222E14[0][vars->f10].f10, &D_00222E14[0][vars->f10].fF0, -1, 1, 1, 0, 1);
                        vars->f48 = player;
                        func_00474368(moby, 0x14, 6);
                    }
                    break;
                }
            }
        }
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        break;
    case 5:
    case 6: {
        s32 looking = 0;
        s32 idle;

        {
            Player *player;
            s32 i;

            for (i = 0, player = D_003660F8[0]; i < 10; player = D_003660F8[++i]) {
                if (player != NULL) {
                    f32 angle = func_00454208(length_xy(player->f1A60), vu0_lane_z_plain(player->f1A60));

                    if (func_00454410(0.0f, angle) > 1.2217305f) {
                        looking = 1;
                    }
                }
            }
        }
        if (looking) {
            vars->f5C++;
        } else {
            vars->f5C = 0;
        }
        if (vars->f5C > 400) {
            func_0045E1E0__pal(0x3092, 0x6CC, 2);
            vars->f5C = 0;
        }
        idle = 0;
        {
            Player *player;
            s32 i;

            for (i = 0, player = D_003660F8[0]; i < 10; player = D_003660F8[++i]) {
                if (player != NULL && D_00171E60[player->f2F10]) {
                    Pad *pad = player->f2F00;

                    if (fabs_asm(pad->f100) < 0.1f || fabs_asm(pad->f104) < 0.1f) {
                        idle = 1;
                    }
                }
            }
        }
        if (idle && D_0021DE3C != 2) {
            vars->f60++;
        } else {
            vars->f60 = 0;
        }
        if (vars->f60 > 2000) {
            func_0045E1E0__pal(0x296C, 0x2E3, 2);
            vars->f60 = 0;
        }
        break;
    }
    }
    if (moby->f20 < 0xE) {
        call_later(func_L01_00456FC8, moby);
        vars->f64 = 100;
        if (vars->f48 != NULL && !func_L01_0062B6C0(0, moby)) {
            func_004E3078(0, 4, moby, &vars->f48->fA0, 0x2120);
        }
    }
    if (moby->f20 >= 0xE) {
        if (vars->f48 != NULL && func_L01_0062B6C0(0, moby)) {
            func_004E2938(0, moby);
        }
        if (vars->f64 != 0) {
            call_later(func_L01_00456FC8, moby);
            func_00453CE8(&vars->f64);
        }
    }
    switch (moby->f20) {
    case 2:
        if (claim_first(&moby->fBE)) {
            func_L01_00458058(D_00222E14[0] + vars->f14);
            vars->f42 = 0x21;
        }
        if (!func_0045E168(0x28EF, 0x267, 2) && func_00453D20(&vars->f42) && IS_QUIET()) {
            func_00474368(moby, 3, -1);
        }
        break;
    case 3:
        if (IS_AHEAD(moby, vars)) {
            break;
        }
        if (claim_first(&moby->fBE)) {
            vars->f44 = object(vars->f14);
            func_L01_004581D8(vars->f44, 1);
            func_L01_004562E8(moby, 1, 1, 0);
        }
        func_0045E2D8(0x28EF, 0x267, 500, 2);
        if (func_L01_00458120(vars->f48, vars->f44, 0)) {
            func_L01_00456848(moby);
            func_00474368(moby, 4, -1);
        }
        break;
    case 4:
        func_L01_00572880(0x28EF, 1);
        if (!func_L01_004569F0(moby, 0)) {
            break;
        }
        if (IS_AHEAD(moby, vars)) {
            break;
        }
        if (claim_first(&moby->fBE)) {
            func_L01_00458020(vars->f44);
            func_L01_004581D8(vars->f44, 0);
            vars->f44 = NULL;
            func_L01_00458058(D_00222E14[0] + vars->f18);
        }
        if (IS_QUIET()) {
            func_00474368(moby, 5, 2);
        }
        break;
    case 5:
        if (IS_AHEAD(moby, vars)) {
            break;
        }
        if (claim_first(&moby->fBE)) {
            func_0054BA08(func_00511CC0(0)->f26E4, 2, 3, 1);
            vars->f42 = 0x21;
        }
        if (!func_0045E1E0__pal(0x28F5, 0x26D, 2) && func_00453D20(&vars->f42) && IS_QUIET()) {
            func_00474368(moby, 6, -1);
        }
        break;
    case 6:
        if (IS_AHEAD(moby, vars)) {
            break;
        }
        if (claim_first(&moby->fBE)) {
            vars->f44 = object(vars->f18);
            func_L01_004581D8(vars->f44, 1);
            func_L01_004562E8(moby, 1, 1, 1);
        }
        if (vars->f38 == 0.0f) {
            func_0045E2D8(0x28F5, 0x26D, 500, 2);
        }
        if (func_L01_00458120(vars->f48, vars->f44, 0)) {
            func_L01_00456848(moby);
            func_00474368(moby, 7, -1);
        }
        break;
    case 7:
        func_L01_00572880(0x28F5, 1);
        if (!func_L01_004569F0(moby, 0)) {
            break;
        }
        if (claim_first(&moby->fBE)) {
            func_L01_004562E8(moby, 1, 0x200, 1);
        }
        func_0045E2D8(0x31B4, 0x6F9, 500, 2);
        if (func_L01_004580B8(vars->f44)) {
            func_L01_00456848(moby);
            func_00474368(moby, 8, -1);
        }
        break;
    case 8:
        func_L01_00572880(0x31B4, 1);
        if (IS_AHEAD(moby, vars)) {
            break;
        }
        if (claim_first(&moby->fBE)) {
            func_L01_004581D8(vars->f44, 0);
            vars->f44 = NULL;
            func_L01_00458058(D_00222E14[0] + vars->f1C);
            D_00222E14[0][vars->f1C].f34 &= ~0x4000;
            vars->f42 = 0x21;
        }
        if (!func_0045E1E0__pal(0x28F7, 0x26F, 2) && func_00453D20(&vars->f42) && IS_QUIET()) {
            func_00474368(moby, 9, -1);
        }
        break;
    case 9:
        if (IS_AHEAD(moby, vars)) {
            break;
        }
        if (claim_first(&moby->fBE)) {
            vars->f44 = object(vars->f1C);
            func_L01_004581D8(vars->f44, 1);
            forget(0x269);
            forget(0x62A);
            func_L01_004562E8(moby, 2, 2, 2);
        }
        if (vars->f38 == 0.0f) {
            func_0045E2D8(0x28F7, 0x26F, 500, 2);
        }
        if (func_L01_00458120(vars->f48, vars->f44, 0)) {
            func_L01_00456848(moby);
            func_00474368(moby, 10, -1);
        }
        break;
    case 10:
        func_L01_00572880(0x28F7, 1);
        if (!func_L01_004569F0(moby, 1)) {
            break;
        }
        if (claim_first(&moby->fBE)) {
            func_L01_004562E8(moby, 1, 0x200, 1);
            D_00222E14[0][vars->f1C].f34 |= 0x4000;
        }
        func_L00_005CABB0(0x31B4, 0x6F9, 500, 2);
        if (func_L01_004580B8(vars->f44)) {
            func_L01_00456848(moby);
            func_00474368(moby, 11, -1);
        }
        break;
    case 11:
        if (IS_AHEAD(moby, vars)) {
            break;
        }
        if (claim_first(&moby->fBE)) {
            func_L01_004581D8(vars->f44, 0);
            vars->f44 = NULL;
            func_0054B7F8(func_00511CC0(0)->f26E4, 2, 3);
        }
        func_00474368(moby, 12, 3);
        break;
    case 12:
        if (IS_AHEAD(moby, vars)) {
            break;
        }
        if (IS_QUIET()) {
            func_00474368(moby, 13, 4);
        }
        break;
    case 13:
        if (!func_0045E1E0__pal(0x2FC9, 0x69D, 2) && IS_QUIET()) {
            func_00474368(moby, 14, -1);
        }
        break;
    case 14:
        if (claim_first(&moby->fBE)) {
            func_L01_00456868(moby);
        }
        func_0045E2D8(0x2F85, 0x65C, 750, 2);
        if (func_00472DF8(&func_00511CC0(vars->f0)->fA0, vars->fC, 0)) {
            func_0045E2D8(0x3096, 0x6D0, 500, 2);
        } else if (!func_0047C378(func_00511CC0(vars->f0)->fA0, vars->f20)) {
            moby->f6A = 0;
        }
        if (func_00472DF8(&func_00511CC0(vars->f0)->fA0, vars->f58, 0)) {
            func_00474368(moby, 15, -1);
        }
        break;
    case 15:
        func_L01_00572880(0x3096, 1);
        func_L01_00572880(0x2F85, 1);
        func_00474368(moby, 16, 5);
        break;
    case 16:
        if (claim_first(&moby->fBE)) {
            func_L00_0062C7A0(0, 0x10, 1);
            func_L00_0062C7A0(1, 0x10, 1);
        }
        if (!func_0045E1E0__pal(0x28F9, 0x271, 2)
            && (IS_QUIET()
                || (D_0021E8A4 == 0 && D_0021E8A8 == 1 && D_00222E14[0][vars->f4].f20 > moby->f20))) {
            func_00474368(moby, 17, -1);
        }
        break;
    case 17:
        hint();
        if (claim_first(&moby->fBE)) {
            s32 i;

            for (i = 0; i < 3; i++) {
                func_L01_00458058(D_00222E14[0] + vars->f24[i]);
                func_L01_004581D8(D_00222E14[0] + vars->f24[i], 1);
            }
        }
        {
            s32 i;

            for (i = 0; i < 3; i++) {
                if (func_L01_004580B8(D_00222E14[0] + vars->f24[i])) {
                    func_00474368(moby, 18, -1);
                    break;
                }
            }
        }
        func_L00_005CABB0(0x28FB, 0x273, 1750, 2);
        if (D_0021E8A4 == 0 && D_0021E8A8 == 1) {
            func_0045E168(0x34EE, 0x7F9, 2);
        }
        break;
    case 18: {
        s32 all;
        s32 i;

        hint();
        all = 1;
        for (i = 0; i < 3; i++) {
            if (!func_L01_004580B8(D_00222E14[0] + vars->f24[i])) {
                all = 0;
            }
        }
        if (all) {
            func_00474368(moby, 19, -1);
        } else {
            func_0045E2D8(0x28FB, 0x273, 2250, 2);
        }
        break;
    }
    case 19:
        func_0045E1E0__pal(0x28FC, 0x274, 2);
        func_00474368(moby, 20, 6);
        break;
    case 20:
        hint();
        func_L01_00572880(0x28FB, 1);
        if (func_00472DF8(&func_00511CC0(vars->f0)->fA0, vars->f54, 0)) {
            func_L00_00621708(D_00222E14[0] + vars->f50, 0x11, -1);
            func_0045E2D8(0x28FC, 0x274, 1500, 2);
            func_0045E2D8(0x3098, 0x6D2, 1500, 2);
        } else {
            func_L01_00572880(0x3098, 1);
            func_L01_00572880(0x28FC, 1);
            func_L01_00572880(0x28FB, 1);
        }
        if (vars->f30 != -1) {
            Handler *handler = func_0046DD08(D_00222E14[0][vars->f30].fBC, 0x14, 8);

            if (handler == NULL || handler->f4 == NULL || !handler->f4(D_00222E14[0] + vars->f30)) {
                break;
            }
        }
        D_0021DEA7 |= 1 << vars->f0;
        break;
    }
    func_L01_00456410(moby);
}
