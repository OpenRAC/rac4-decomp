/* BYTES 46/148 (17 words differ). The vector-lane extraction and network event setup are scheduled differently. */
/* cflags: -mno-split-addresses */
/* venv/Scripts/python.exe -B tools/check_func.py --version us func_005198B8 nonmatching/game/func_005198B8.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0xA99];
    u8 fA99;
    u8 padA9A[2];
    u8 fA9C;
} Type1;

typedef struct {
    u8 pad0[0x2F10];
    u8 f2F10;
    u8 pad2F11[0x17];
    Type1 *f2F28;
} Type2;

typedef struct {
    f32 pos[3];
    u8 fC, fD, fE;
} Type3;

extern u8 D_00172160[];
extern s32 D_00212134;
extern void func_01E9E270(s32, s32, s32, s32, s32, Type3 *);

/* Pack a position and three entity bytes for the network event. */
void func_005198B8(Type2 *arg0, const vu0_q *position, s32 arg2)
{
    Type3 event;
    Type1 *state = arg0->f2F28;
    vu0_q pos;

    event.fD = arg0->f2F10;
    event.fC = state->fA9C;
    event.fE = state->fA99;
    if (arg2)
        event.fE |= 0x40;

    pos = *position;
    event.pos[2] = vec_z(pos);
    event.pos[0] = vec_x(pos);
    event.pos[1] = vec_y(pos);

    if (*(s32 *)(D_00172160 + 0x258) == 0)
        func_01E9E270(D_00172160[0x7F8], *(s32 *)(D_00172160 + 8),
                      -1, D_00212134, 16, &event);
}
