#include "common.h"
#include "names/pal/game.h"

typedef struct Moby {
    u8 _p0[0xBC];
    s16 xBC;
    u8 _pBE[0xF8 - 0xBE];
    f32 xF8;
} Moby;

typedef struct Player Player;
typedef struct PVTable {
    u8 _p0[0x4C];
    s32 (*x4C)(Player *);
} PVTable;

struct Player {
    u8 _p0[0x14];
    PVTable *vt;
    u8 _p18[0xB8 - 0x18];
    f32 xB8;
    u8 _pBC[0x2EC - 0xBC];
    Moby *x2EC;
    u8 _p2F0[0x22F0 - 0x2F0];
    s32 x22F0;
    u8 _p22F4[0x2310 - 0x22F4];
    s32 x2310;
    u8 _p2314[0x2318 - 0x2314];
    s32 x2318;
    u8 _p231C[0x25CC - 0x231C];
    s32 x25CC;
    u8 _p25D0[0x265A - 0x25D0];
    u8 x265A;
    u8 _p265B[0x26E4 - 0x265B];
    s32 x26E4;
    u8 _p26E8[0x2F54 - 0x26E8];
    Moby *x2F54;
};

extern s32 func_00523BD8(Player *, s32, s32, void *);
extern f32 angle_distance(f32, f32);
extern s32 func_L00_006CF328(Player *, s32);
extern s32 func_L00_00705F90(s32, Moby *);
extern void func_L00_00705F70(s32, Moby *);
extern void func_0054BDB8(s32, s32, Moby *);
extern void func_L00_006215A0(s32, s32);
extern s32 func_L00_006215C0(s32);

void func_L00_006BA3F0(Player *p)
{
    s32 buf[20];
    s32 h;
    Moby *m;
    s32 kind;
    s32 far;
    s32 near;
    s32 v;

    if (p == 0) {
        return;
    }
    if (p->x2318 != 11) {
        return;
    }
    h = p->x26E4;
    m = p->x2EC;
    kind = func_00523BD8(p, 0, 1, buf);
    if (m != 0 && m->xBC == 0x206B && angle_distance(p->xB8, m->xF8) < 0.7853982f) {
        far = 0;
        if (func_L00_006CF328(p, 0) != 0) {
            far = p->x2310 >= 0x13;
        }
        near = 0;
        if (kind == 8 || kind == 4) {
            near = 1;
        }
        v = func_L00_00705F90(h, m);
        if (far || near) {
            if (v == 0) {
                func_0054BDB8(h, p->x22F0, m);
                func_L00_006215A0(p->vt->x4C(p), 1);
                p->x2F54 = m;
            }
            p->x265A = 1;
            return;
        }
        if (v != 0 && p->x25CC != 0x23 && p->x25CC != 0x24) {
            func_L00_00705F70(h, m);
            func_L00_006215A0(p->vt->x4C(p), 0);
        }
        return;
    }
    if (p->x2F54 != 0 && func_L00_00705F90(h, p->x2F54) != 0 && p->x25CC != 0x23 && p->x25CC != 0x24) {
        func_L00_00705F70(h, p->x2F54);
        func_L00_006215A0(p->vt->x4C(p), 0);
        p->x2F54 = 0;
        return;
    }
    if (func_L00_006215C0(p->vt->x4C(p)) != 0) {
        func_L00_006215A0(p->vt->x4C(p), 0);
    }
}
