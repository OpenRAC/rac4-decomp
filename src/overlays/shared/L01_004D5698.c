/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x98];
    s32 f98;
} Linked;

typedef struct {
    u8 pad0[0x2F0];
    s32 f2F0;
    u8 pad2F4[0x31C - 0x2F4];
    s32 f31C;
    s32 f320;
    u8 pad324[0x348 - 0x324];
    Linked *f348;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0xAC - 0x20];
    Vars *fAC;
} Moby;

typedef struct {
    u8 pad0[0x27B];
    u8 f27B;
} Other;

typedef struct {
    s32 f0;
    u8 pad4[0x25CC - 4];
    s32 f25CC;
    u8 pad25D0[0x2E20 - 0x25D0];
    f32 f2E20;
    u8 pad2E24[0x2EFC - 0x2E24];
    Other *f2EFC;
    u8 pad2F00[0x2F14 - 0x2F00];
    s32 f2F14;
} Player;

typedef struct {
    u8 pad0[0x67];
    u8 f67;
} Info;

typedef struct {
    u8 pad0[0x2F14];
    s32 f2F14;
} Owner;

typedef struct {
    s32 f0;
    u8 pad4[0x2B0 - 4];
    Info *f2B0;
    u8 pad2B4[4];
    Owner *f2B8;
    Owner *f2BC;
} Turret;

extern const s32 D_00220630;
extern u32 D_00220628;
extern u32 D_00220620;
extern u32 func_00511298(s32);
extern void *func_005112C8(s32);
extern s32 func_0053F550(void *);
extern s32 func_L01_004D53B8(Moby *, Vars *, vu0_q *);
extern void *func_L01_006AE9E8(s32);

/* Copies a point and raises it by half a unit. */
static __inline__ void raise_point(vu0_q *out, const vu0_q *in) {
    *out = *in;
    *out = vu0_add_z(*out, vu0_const_x(0x3F000000));
}

/* Returns the handle of an enemy player or manned turret that this moby's search finds, or the
   local team handle when there is none or the moby's team takes no part. The do/while(0) around
   the handle's word lookup is only there to give the registers of the disc. */
s32 func_L01_004D5698(Moby *moby, s32 force) {
    Vars *vars = moby->fAC;
    vu0_q pos;
    s32 targets[12];
    s32 count;
    s32 team;
    s32 handle;
    s32 saved;
    s32 owner;
    s32 i;

    team = vars->f31C;
    owner = vars->f2F0;
    raise_point(&pos, &moby->f10);
    if (owner == D_00220630 || force) {
        if (team != -2) {
            count = 0;
            saved = 0;
            if (vars->f348 != 0) {
                saved = vars->f348->f98;
                vars->f348->f98 = 0;
            }
            handle = func_L01_004D53B8(moby, vars, &pos);
            if (handle != 0) {
                targets[0] = handle;
                count = 1;
            }
            if (vars->f348 != 0) {
                vars->f348->f98 = saved;
            }
            if (handle != 0) {
                for (i = 0; i < count; i++) {
                    u32 id;
                    Player *obj;

                    handle = targets[i];
                    if (handle == 0) return D_00220630;
                    do { id = func_00511298(handle); } while (0);
                    obj = (Player *)func_005112C8(handle);
                    if (obj != 0) {
                        switch ((obj->f0 & D_00220628) >> D_00220620) {
                        case 0: {
                            s32 state;
                            u8 flag;

                            if (vars->f320 == 0 && obj->f2F14 != team && !(obj->f2E20 <= 0.0f) &&
                                (state = obj->f25CC) != 0x39 && state != 0x68 && state != 0x6A && state != 0x76 &&
                                state != 0x7A && state != 0x7B && state != 0x7E && state != 0x7F && state != 0x94 &&
                                state != 0x99 && func_0053F550(obj) == 0) {
                                if (!(flag = (obj->f2EFC != 0 && obj->f2EFC->f27B != 0 && obj->f25CC == 0x31))) {
                                    if (obj->f25CC != 0x31) {
                                        if (id != D_00220630) return obj->f0;
                                    }
                                }
                            }
                            break;
                        }
                        case 2: {
                            Turret *turret = (Turret *)func_L01_006AE9E8(handle);

                            if (turret->f2B0->f67 != 7 && turret->f2B0->f67 != 0xA) {
                                if (turret->f2B8 == 0) {
                                    if (turret->f2BC == 0) break;
                                } else if (turret->f2B8->f2F14 == team) {
                                    break;
                                }
                                if (turret->f2BC == 0 || turret->f2BC->f2F14 != team) return turret->f0;
                            }
                            break;
                        }
                        case 1:
                        case 3:
                        case 4:
                        case 5:
                        case 6:
                            break;
                        }
                    }
                }
            }
        }
    }
    return D_00220630;
}
