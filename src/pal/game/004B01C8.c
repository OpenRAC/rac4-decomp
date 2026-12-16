/* cflags: -O2 -G16 -fopt-stack -mno-check-zero-division -ffunction-sections */
#include "common.h"
#include "pal/record_001F1480.h"
#include "pal/record_003093A0.h"

typedef struct { s32 a; s32 b; u8 c; u8 pad[3]; } Entry;
typedef struct { s32 a; s32 b; } Pair;
typedef struct { s32 pad[10]; s32 active[4]; s32 pad2[4]; s32 timer[4]; } State;
extern Entry D_003D9318[];
extern s32 D_0021EE54;
extern s32 D_0021EE58;
extern s32 D_0021DE98;
extern s32 D_002217C0;
extern s32 D_00221318;
extern u32 D_0021DAF0;
s32 D_0021F73C__pal = 0;
extern void func_00449A28(s32 *a, void (*b)(void *), s32 c);
extern s32 func_00453CE8(s32 *arg0);
extern void func_0045E168(s32, s32, s32);
extern s32 func_0047CD08(Pair *out, s32 i, s32 b);
extern void func_0047CA28(void *);
extern u8 *func_0047DE20(void);
extern s32 func_00506BB8(void);

void func_004AF7A0(void)
{
    State *flags = (State *)((u8 *)D_003093A0 + func_00506BB8() * 0x64);
    Pair cur;
    s32 i;

    if (D_0021EE54 == 0 && D_0021EE58 == 0) {
        if (func_00453CE8(&D_002217C0)) {
            D_002217C0 = 0x14;
            for (i = 0; i < 4; i++) {
                if (flags->active[i] != 0)
                    continue;
                if (func_0047CD08(&cur, i, D_003D9318[i].b)) {
                    switch (cur.a) {
                    case 2:
                        func_0045E288(0x3460, 0x7F1, 0x3E8, 2);
                        break;
                    case 10:
                        if ((u32)D_001F1480[1681].f4 < D_0021DAF0)
                            D_001F1480[1681].f4 = D_0021DAF0;
                        break;
                    case 11:
                        if (D_0021DAF0 - D_001F1480[1681].f4 < 0x1388)
                            func_0045E168(0x333A, 0x785, 2);
                        break;
                    case 5:
                        func_0045E288(0x292A, 0x2A1, 0x15E, 2);
                        break;
                    case 6:
                        func_0045E288(0x292E, 0x2A5, 0x1F4, 2);
                        break;
                    case 12:
                        break;
                    case 9:
                        if (D_0021DE98 != 1)
                            func_0045E168(0x2987, 0x2FE, 2);
                        func_0045E2D8(0x3202, 0x709, 0x5DC, 2);
                        break;
                    }
                    if (D_003D9318[i].a != cur.a || D_003D9318[i].b != cur.b) {
                        D_003D9318[i].a = cur.a;
                        D_003D9318[i].b = cur.b;
                        if (D_003D9318[i].a != 1)
                            flags->timer[i] = 0x5A;
                    }
                    if (D_003D9318[i].a == 9) {
                        if (func_0047DE20()[3] == 0)
                            flags->timer[i] = 0x5A;
                    }
                } else {
                    D_003D9318[i].a = 0;
                    D_003D9318[i].b = 0;
                    flags->timer[i] = 0;
                }
            }
        }
        if (D_003D9318[3].a == 2)
            func_00449A28(&D_00221318, func_0047CA28, D_003D9318[3].b);
    }
    D_0021F73C__pal |= 2;
}

s32 D_0021F7C8[4] = {13, 12, 11, 16};
extern u32 func_00499650(s32, s32);
extern s32 func_00498E58(s32);
extern u32 func_004996F8(s32, s32);

u32 func_004AFBC0(s32 row)
{
    u32 context = func_00506BB8();
    u32 color;
    if (D_0021EE54 == 0 && D_0021EE58 == 1) {
        color = func_00499650(4, 3);
        if (func_00498E58(context < 1) == *(s32 *)((u32)D_0021F7C8 + ((u32)row << 2))) {
            u32 alpha = color >> 24;
            f32 scaled = (f32)alpha;
            color = ((u32)(s32)(scaled * 0.2f) << 24) | (color & 0x00FFFFFF);
        }
    } else {
        s32 kind = *(s32 *)((u32)D_003D9318 + (u32)row * 12);
        switch (kind) {
        case 9:
            color = func_00499650(4, 3);
            break;
        case 12:
            color = func_004996F8(0, 2);
            break;
        default:
            color = 0x80D0D0D0;
            break;
        }
    }
    return color;
}

typedef int Quad __attribute__((mode(TI)));
typedef struct Player {
    u8 pad[0xA0];
    Quad position;
} Player;
extern Player *D_0021EE38;
extern s32 D_002217B0;
f32 D_0021F738__pal = 0.0f;

extern void func_0047D970(u8 *, s32);
/* The caller passes the full position in a0. The callee ignores it. */
extern void func_0047D7B0__pal(Quad, s32, s32);
extern s32 func_004A1A60(s32 *, s32);
extern s32 func_00505410(u32, f32);
extern s32 func_0047CE20(u32);
extern s32 func_00505238(s32, u32);
extern s32 func_00504238(s32, f32, f32);
extern s32 func_00498158(s32, s32);
extern void func_004AF168(void);
extern void func_004A90A0(void);
extern s32 func_004981F8(s32, s32);

/* Activate one of the four HUD rows for the current player. */
void func_004B01C8__pal(s32 row)
{
    s32 player = func_00506BB8();
    PalRecord003093A0 *hud = &D_003093A0[player];

    if (!D_0021EE54 && !D_0021EE58) {
        s32 handle;

        if (D_003D9318[row].b)
            func_0047D970((u8 *)D_003D9318[row].b, 0);
        else
            func_0047D7B0__pal(D_0021EE38->position, D_003D9318[row].a, 0);
        hud->value[1][row] = 15;
        hud->value[3][row] = 0;
        D_0021F738__pal = 4.0f;
        D_0021F73C__pal |= 8;
        func_00505410(func_004A1A60(&D_002217B0, 100), 1.0f);
        handle = func_004A1A60(&D_002217B0, 100);
        func_00505238(handle, func_0047CE20(D_003D9318[row].a));
        func_00504238(func_004A1A60(&D_002217B0, 100), 0.128f, 0.7f);
    } else if (func_00498158(player, D_0021F7C8[row])) {
        func_004AF168();
        func_004A90A0();
        hud->value[1][row] = 15;
        hud->value[3][row] = 0;
        func_004981F8(player, D_0021F7C8[row]);
    }
}
