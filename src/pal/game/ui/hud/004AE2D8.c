#include "common.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 b[16];
} Blob16;

typedef struct {
    s32 x0;
    s32 x4;
} Cur;

typedef struct {
    s32 a;
    s32 b;
} Pair;

typedef struct {
    u8 pad0[0xB444];
    s32 xB444;
    u8 padB448[0xB8C8 - 0xB448];
    Pair tblB8C8[20];
    u8 padB968[0xC330 - 0xB968];
    Pair tblC330[20];
} Big;

extern s32 is_online_game;
extern s32 D_0021EE58;
extern Cur D_00308C60[];
extern Blob16 D_00308C70;
extern Blob16 D_003D91B0[];
extern Big D_001C20C0;

extern void func_00163550(s32 repeat);
extern u32 func_001638B0(s32 a0, u32 a1, u32 a2, u32 a3, u32 a4, s32 a5, s32 a6);
extern void *func_004A37A8(s32);
extern s32 func_004A3AF0(void *, void *, s32);
extern void *func_00497120(void);

/* Picks the map picture for a level number and variant, reads it from disc and hands it to the
   unpacker; does nothing when it is already loaded. */
void func_004AE2D8(s32 a0, s32 a1)
{
    s32 r;
    s32 n;
    s32 idx;
    Big *s;
    void *o;

    r = a0 % 20;
    if (r == 5 && a1 == 1) {
        n = 9;
    } else if (r == 1 && is_online_game == 0 && D_0021EE58 == r) {
        n = 12;
    } else {
        s32 f = a1 == 1;
        if (r != 14) {
            f = 0;
        }
        n = 3;
        if (f == 0) {
            n = r;
        }
    }
    if (n == D_00308C60[0].x4) {
        return;
    }
    idx = (n - 1) % 20;
    D_00308C60[0].x4 = n;
    if (n > 0) {
        s = &D_001C20C0;
        if ((s->tblB8C8[idx].b << 11) <= 0x20800) {
            if (is_online_game != 1) {
                func_00163550(1);
                func_001638B0(0, (u32)func_00497120(), s->tblB8C8[idx].a + s->xB444,
                              s->tblB8C8[idx].b, 0, 0, 0);
            } else {
                func_00163550(1);
                func_001638B0(0, (u32)func_00497120(), s->tblC330[idx].a + s->xB444,
                              s->tblC330[idx].b, 0, 0, 0);
            }
            D_00308C70 = D_003D91B0[idx];
            o = func_004A37A8(0);
            func_004A3AF0(o, func_00497120(), 0);
            return;
        }
    }
    func_004A3AF0(func_004A37A8(0), 0, 0);
    D_00308C70 = D_003D91B0[0];
}
