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

extern s32 D_0023F550[];
extern Result D_001E0DF8;
extern Name *D_L00_0021E070;
extern char D_00220EB0[], D_00220EB8[];
extern s32 *D_0021DE2C;
extern Player D_00339500[];
extern s32 D_00354690[];
extern s32 D_0021DE98;
extern Message D_001F1480[];
extern Display D_0023F380;
extern s32 D_0021EE48, D_0021DF4C;
extern u8 D_00171E75[];
extern s32 D_001D3FC0[];

extern const char *func_0045E850(s32);
extern s32 func_0011D920(char *, const char *, ...);
extern const char *func_0053FB68(s32);
extern s32 func_0045D9C8(s16, s16, s32);
extern s32 func_0045E0A0(s16);
extern void func_00496E78(s32, u32, s32);
extern s32 func_00496E38(s32);
extern void func_00496E18(s32);
extern void func_00454B68(s32);
extern s32 func_00457220(const char *, s32);
extern void func_0044ABC0(s32, s32, s32, s32, s32, s32);
extern void func_00469610(f32, f32, f32, f32, s32, s32);
extern void func_00455288(f32, f32, f32, u64, const char *, s32, f32, s32, s32, u64, f32, f32);

/* Format the round result, register the message and draw the result banner. */
s32 func_00542758(void)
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
    f32 scale;

    if (D_0023F550[0])
        return 0;
    color = 0x80D6CBBE;
    message = -1;
    id = -1;
    if (D_001E0DF8.player != -1) {
        func_0011D920(text, D_00220EB0, D_L00_0021E070[D_001E0DF8.player].name, func_0045E850(0x2CF0));
        found = 0;
        for (i = 0, player = D_00339500; i < *D_0021DE2C; i++, player = &D_00339500[i]) {
            if (player->id == D_001E0DF8.player) {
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
    } else if (D_001E0DF8.team != -1) {
        func_0011D920(text, func_0045E850(0x1B9F), func_0053FB68(D_001E0DF8.team));
        switch (D_001E0DF8.team) {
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
            for (k = 0, member = D_00339500; k < *D_0021DE2C; k++, member = &D_00339500[k]) {
                if (member->team == D_001E0DF8.team) {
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
        func_0011D920(text, D_00220EB8, func_0045E850(0x3477));
    } else {
        id = 0x34F4;
        message = 0x7FF;
        func_0045D9C8(id, message, 2);
        func_0011D920(text, D_00220EB8, func_0045E850(0x185E));
    }
    if (id != -1 && message != -1) {
        if ((D_001F1480[message].flags & (1U << ((D_0021DE98 - 1) % 20))) && !D_0023F380.active && !func_0045E0A0(id)) {
            D_0023F380.active = 1;
            D_0023F380.timer = 50;
        }
        D_001F1480[0x7FD].flags |= (1U << ((D_0021DE98 - 1) % 20));
        D_001F1480[0x7FE].flags |= (1U << ((D_0021DE98 - 1) % 20));
        D_001F1480[0x7FF].flags |= (1U << ((D_0021DE98 - 1) % 20));
        D_001F1480[0x800].flags |= (1U << ((D_0021DE98 - 1) % 20));
    }
    for (j = 0, local = D_00339500; j < *D_0021DE2C; j++, local = &D_00339500[j]) {
        func_00496E78(local->controller, 32, 0);
        if (func_00496E38(local->controller))
            func_00496E18(local->controller);
    }
    old = D_0021DF4C;
    x = 0;
    y = 0;
    height = 0;
    scale = 1.0f;
    font = 1;
    switch (D_0021EE48) {
    case 0:
        y = -140;
        height = 40;
        if ((u32)(D_00171E75[0] - 2) < 4) {
            height = 20;
            font = 0;
        }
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
    func_00454B68(font);
    width = func_00457220(text, -1) + 10;
    if ((D_0021EE48 == 2 || D_0021EE48 == 3) && D_00171E75[0] == 5) {
        scale = 0.85f;
        width *= scale;
        height *= scale;
    }
    func_0044ABC0(D_001D3FC0[1] / 2 + y, D_001D3FC0[1] / 2 + y + height,
                 D_001D3FC0[0] / 2 - width / 2 + x, D_001D3FC0[0] / 2 + width / 2 + x, 51, 0x33423E39);
    func_00469610(D_001D3FC0[1] / 2 + y, D_001D3FC0[1] / 2 + y + height,
                  D_001D3FC0[0] / 2 - width / 2 + x, D_001D3FC0[0] / 2 + width / 2 + x, 51, 0x6080786D);
    func_00455288(D_001D3FC0[0] / 2 + x, D_001D3FC0[1] / 2 + y + 2.0f * scale, scale,
                  color, text, -1, scale, 1, 1, 0x80000000ULL, 2.0f, 2.0f);
    func_00454B68(old);
    return 0;
}
