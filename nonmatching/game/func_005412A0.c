/* Not matching yet: BYTES 20/1836 (8 words differ) (tools/try_func.py func_005412A0 --diff). Not part of the build. */
/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
#include "common.h"

typedef struct {
    char name[16];
} Name;

typedef struct {
    u8 pad0[0x1C];
    s32 team, player;
} Result;

typedef struct {
    u8 pad0[0x2F10];
    s32 id, team;
    u8 pad2F18[0xD2];
    u8 controller;
    u8 pad2FEB[0x205];
} Player;

typedef struct {
    s32 first, second;
    u32 flags;
} Message;

typedef struct {
    u8 pad0[0x24];
    s16 timer;
    u8 pad26, active;
} Display;

extern s32 D_0023F450[];
extern Result D_001E0D78;
extern Name *D_0021DFE8;
extern char D_00220E10[], D_00220E18[];
extern s32 *D_0021DDA4;
extern Player D_00339500[];
extern s32 D_00354690[];
extern s32 D_0021DE10;
extern Message D_001F1400[];
extern Display D_0023F280;
extern s32 D_0021EDC8, D_0021DEC4;
extern s32 D_001D3F40[];

extern const char *func_0045E038(s32);
extern s32 func_0011D920(char *, const char *, ...);
extern const char *func_0053FB68(s32);
extern s32 func_0045D9C8(s16, s16, s32);
extern s32 func_0045D888(s16);
extern void func_00496E78(s32, u32, s32);
extern s32 func_00496E38(s32);
extern void func_00496E18(s32);
extern void func_00454350(s32);
extern s32 func_00457220(const char *, s32);
extern void func_0044ABC0(s32, s32, s32, s32, s32, s32);
extern void func_00469610(f32, f32, f32, f32, s32, s32);
extern void func_00454A70(f32, f32, f32, f32, u64, const char *, s32, s32, s32, u64, f32, f32);

static __inline__ void draw_banner_text(s32 x, s32 y, u64 color, const char *text)
{
    func_00454A70(x, y, 1.0f, 1.0f, color, text, -1, 1, 1, 0x80000000ULL, 2.0f, 2.0f);
}

/* Format the round result, register the message and draw the result banner. */
s32 func_005412A0(void)
{
    char text[64];
    s32 i;
    s32 found;
    Player *player, *local;
    Player *member;
    s32 k, sameTeam;
    s32 j;
    s32 id, message;
    u32 color;
    s32 x, y, height, width, old, font;

    if (D_0023F450[0])
        return 0;
    color = 0x80D6CBBE;
    message = -1;
    id = -1;
    if (D_001E0D78.player != -1) {
        func_0011D920(text, D_00220E10, D_0021DFE8[D_001E0D78.player].name, func_0045E038(0x2CF0));
        found = 0;
        for (i = 0, player = D_00339500; i < *D_0021DDA4; i++, player = &D_00339500[i]) {
            if (player->id == D_001E0D78.player) {
                found = 1;
                break;
            }
        }
        if (found) {
            id = 0x339F;
            message = 0x7E0;
            func_0045D9C8(id, message, 2);
        } else {
            id = 0x33A0;
            message = 0x7E1;
            func_0045D9C8(id, message, 2);
        }
    } else if (D_001E0D78.team != -1) {
        func_0011D920(text, func_0045E038(0x1B9F), func_0053FB68(D_001E0D78.team));
        switch (D_001E0D78.team) {
        case 0:
            id = 0x33A1;
            message = 0x7E2;
            func_0045D9C8(id, message, 2);
            break;
        case 1:
            id = 0x33A2;
            message = 0x7E3;
            func_0045D9C8(id, message, 2);
            break;
        case 2:
            id = 0x33A3;
            message = 0x7E4;
            func_0045D9C8(id, message, 2);
            break;
        case 3:
            id = 0x33A4;
            message = 0x7E5;
            func_0045D9C8(id, message, 2);
            break;
        case 4:
            id = 0x33A7;
            message = 0x7E8;
            func_0045D9C8(id, message, 2);
            break;
        case 5:
            id = 0x33A6;
            message = 0x7E7;
            func_0045D9C8(id, message, 2);
            break;
        case 6:
            id = 0x34F1;
            message = 0x7FC;
            func_0045D9C8(id, message, 2);
            break;
        case 7:
            id = 0x33A5;
            message = 0x7E6;
            func_0045D9C8(id, message, 2);
            break;
        default:
            sameTeam = 0;
            for (k = 0, member = D_00339500; k < *D_0021DDA4; k++, member = &D_00339500[k]) {
                if (member->team == D_001E0D78.team) {
                    sameTeam = 1;
                    break;
                }
            }
            if (sameTeam) {
                id = 0x339F;
                message = 0x7E0;
                func_0045D9C8(id, message, 2);
            } else {
                id = 0x33A0;
                message = 0x7E1;
                func_0045D9C8(id, message, 2);
            }
            break;
        }
    } else if (D_00354690[0] != 1) {
        id = 0x34F3;
        message = 0x7FE;
        func_0045D9C8(id, message, 2);
        func_0011D920(text, D_00220E18, func_0045E038(0x3477));
    } else {
        id = 0x34F4;
        message = 0x7FF;
        func_0045D9C8(id, message, 2);
        func_0011D920(text, D_00220E18, func_0045E038(0x185E));
    }
    if (id != -1 && message != -1) {
        if ((D_001F1400[message].flags & (1U << ((D_0021DE10 - 1) % 20))) && !D_0023F280.active && !func_0045D888(id)) {
            D_0023F280.active = 1;
            D_0023F280.timer = 60;
        }
        D_001F1400[0x7FD].flags |= (1U << ((D_0021DE10 - 1) % 20));
        D_001F1400[0x7FE].flags |= (1U << ((D_0021DE10 - 1) % 20));
        D_001F1400[0x7FF].flags |= (1U << ((D_0021DE10 - 1) % 20));
        D_001F1400[0x800].flags |= (1U << ((D_0021DE10 - 1) % 20));
    }
    for (j = 0, local = D_00339500; j < *D_0021DDA4; j++, local = &D_00339500[j]) {
        func_00496E78(local->controller, 32, 0);
        if (func_00496E38(local->controller))
            func_00496E18(local->controller);
    }
    old = D_0021DEC4;
    do {
    x = 0;
    y = 0;
    height = 0;
    font = 1;
    switch (D_0021EDC8) {
    case 0:
        y = -140;
        height = 40;
        break;
    case 1:
        y = -60;
        height = 20;
        font = 0;
        break;
    case 2:
    case 3:
        x = 20;
        y = -60;
        height = 20;
        font = 0;
        break;
    }
    func_00454350(font);
    width = func_00457220(text, -1) + 10;
    func_0044ABC0(D_001D3F40[1] / 2 + y, D_001D3F40[1] / 2 + y + height,
                 D_001D3F40[0] / 2 - width / 2 + x, D_001D3F40[0] / 2 + width / 2 + x, 51, 0x33423E39);
    func_00469610(D_001D3F40[1] / 2 + y, D_001D3F40[1] / 2 + y + height,
                  D_001D3F40[0] / 2 - width / 2 + x, D_001D3F40[0] / 2 + width / 2 + x, 51, 0x6080786D);
    draw_banner_text(D_001D3F40[0] / 2 + x, D_001D3F40[1] / 2 + y + 2, color, text);
    func_00454350(old);
    } while (0);
    return 0;
}
