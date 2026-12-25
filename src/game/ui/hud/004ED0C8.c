/* cflags: @divpad */
#include "common.h"
#include "names/core.h"
#include "names/game.h"

typedef struct {
    u8 pad0[8];
    s16 weapon;
    s16 level;
} State;

typedef struct {
    u8 pad0[8];
    s16 name;
} Item;

typedef struct {
    u8 pad0[0x20];
    s16 name;
} Upgrade;

extern State D_00327A60;
extern char D_002208D0[];
s32 D_002208BC = 0;
s32 D_002208C0 = 0x4D2;
s32 D_002208C4 = 0x11D7;
s32 D_002208C8 = 0;

extern void func_00454A70(f32, f32, unsigned long, const char *, s32, f32, f32, s32, s32, unsigned long, f32, f32);
extern s32 func_004ECAC0(s32, s32, s32, u8, s32);
extern const char *text_get(s32);
extern Item *weapon_def_get(s32, s32);
extern s32 func_0054A268(s32, s32);
extern Upgrade *func_00549AE8(s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern s32 libc_strlen(const char *);

/* Draws the weapon level-up screen: the weapon's name and level, its next upgrade and the XP total counting up. */
void func_004ED0C8(void) {
    char number[16];
    char score[0x10];
    Item *item;
    const char *name;
    s32 length;
    s32 scoreLength;
    s32 weapon = D_00327A60.weapon;
    s32 level;
    s32 x;
    f32 left = 460.0f;
    f32 t;

    item = weapon_def_get(weapon, 0);
    level = D_00327A60.level;
    libc_sprintf(number, D_002208D0, level + 2);
    length = libc_strlen(number);
    if (length >= 2) {
        left = 445.0f;
    }
    func_00454A70(left, 110.0f, 0x78FFFFFF, text_get(0x2F20), -1, 2.0f, 2.0f, 2, 0, 0x80000000UL, 0.0f, 0.0f);
    func_00454A70(500.0f, 110.0f, 0x78FFFFFF, number, length, 2.0f, 2.0f, 2, 0, 0x80000000UL, 0.0f, 0.0f);
    func_00454A70(500.0f, 90.0f, 0x784078FF, text_get(item->name), -1, 1.4f, 1.4f, 2, 0, 0x80000000UL, 0.0f, 0.0f);
    if (level < 9) {
        name = text_get(func_00549AE8(func_0054A268(weapon, level + 1))->name);
        func_00454A70(420.0f, 389.0f, 0x78FFFFFF, name, -1, 1.4f, 1.4f, 2, 0, 0x80000000UL, 0.0f, 0.0f);
        func_00454A70(380.0f, 355.0f, 0x784078FF, text_get(0x2558), -1, 1.4f, 1.4f, 2, 0, 0x80000000UL, 0.0f, 0.0f);
    }
    libc_sprintf(score, D_002208D0, D_002208C0);
    scoreLength = libc_strlen(score);
    if (D_002208BC == 0) {
        func_00454A70(170.0f, 350.0f, 0x78787878, score, scoreLength, 2.0f, 2.0f, 0, 0, 0x80000000UL, 0.0f, 0.0f);
        if (D_002208C8 == 20) {
            D_002208C8 = 0;
            D_002208BC = 1;
        } else {
            D_002208C8++;
        }
    } else if (D_002208BC == 1) {
        t = D_002208C8 / 30.0f;
        func_00454A70(170.0f, t * 50.0f + 350.0f, ((s32)((1.0f - t) * 100.0f + 80.0f) << 24) | 0x787878, score, scoreLength,
                      2.0f - t * 0.5f, 2.0f - t * 0.5f, 0, 0, 0x80000000UL, 0.0f, 0.0f);
        if (D_002208C8 == 30) {
            D_002208C8 = 0;
            D_002208BC = 2;
        } else {
            D_002208C8++;
        }
    } else {
        x = 100;
        if (D_002208C4 / 10000 > 0) {
            func_004ECAC0(0, 170, 340, D_002208C4 / 10000 + '0', 5);
            x = 120;
        }
        if (D_002208C4 / 1000 > 0) {
            func_004ECAC0(1, x + 70, 340, D_002208C4 % 10000 / 1000 + '0', 4);
            x += 20;
        }
        if (D_002208C4 / 100 > 0) {
            func_004ECAC0(2, x + 70, 340, D_002208C4 % 1000 / 100 + '0', 3);
            x += 20;
        }
        func_004ECAC0(3, x + 70, 340, D_002208C4 % 100 / 10 + '0', 2);
        func_004ECAC0(4, x + 90, 340, D_002208C4 % 10 + '0', 1);
        func_00454A70(170.0f, 387.0f, 0x78787878, score, scoreLength, 1.5f, 1.5f, 0, 0, 0x80000000UL, 0.0f, 0.0f);
    }
    if (weapon == 8) {
        name = text_get(0x34B2);
    } else {
        name = text_get(0x1604);
    }
    func_00454A70(85.0f, 355.0f, 0x784078FF, name, -1, 1.3f, 1.3f, 0, 0, 0x80000000UL, 0.0f, 0.0f);
}
