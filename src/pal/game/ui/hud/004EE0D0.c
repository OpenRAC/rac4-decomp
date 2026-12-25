/* cflags: @divpad */
#include "common.h"
#include "names/pal/core.h"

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

typedef struct {
    u8 pad00[0xBD];
    u8 language;
} Options;

extern State D_00327A60;
extern Options D_00171DB8;
extern char D_00220970[];
s32 D_0022095C = 0;
s32 D_00220960 = 0x4D2;
s32 D_00220964 = 0x11D7;
s32 D_00220968 = 0;

extern void func_00455288(f32, f32, unsigned long, const char *, s32, f32, f32, s32, s32, unsigned long, f32, f32);
extern s32 func_004EDAC8(s32, s32, s32, u8, s32);
extern const char *func_0045E850(s32);
extern Item *func_0054A290__pal(s32, s32);
extern s32 func_0054B7D0(s32, s32);
extern Upgrade *func_0054B050(s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern s32 libc_strlen(const char *);

/* Whether the text language is one of the numbers 2 to 5: for them the upgrade's name stands lower. */
static __inline__ s32 is_long(u8 language) {
    return language >= 2 && language <= 5;
}

/* Draws the weapon level-up screen: the weapon's name and level, its next upgrade and the XP total counting up. */
void func_004EE0D0(void) {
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

    item = func_0054A290__pal(weapon, 0);
    level = D_00327A60.level;
    libc_sprintf(number, D_00220970, level + 2);
    length = libc_strlen(number);
    if (length >= 2) {
        left = 445.0f;
    }
    func_00455288(left, 110.0f, 0x78FFFFFF, func_0045E850(0x2F20), -1, 2.0f, 2.0f, 2, 0, 0x80000000UL, 0.0f, 0.0f);
    func_00455288(500.0f, 110.0f, 0x78FFFFFF, number, length, 2.0f, 2.0f, 2, 0, 0x80000000UL, 0.0f, 0.0f);
    func_00455288(500.0f, 90.0f, 0x784078FF, func_0045E850(item->name), -1, 1.4f, 1.4f, 2, 0, 0x80000000UL, 0.0f, 0.0f);
    if (level < 9) {
        f32 y = 389.0f;

        if (is_long(D_00171DB8.language)) {
            y = 415.0f;
        }
        name = func_0045E850(func_0054B050(func_0054B7D0(weapon, level + 1))->name);
        func_00455288(420.0f, y, 0x78FFFFFF, name, -1, 1.4f, 1.4f, 2, 0, 0x80000000UL, 0.0f, 0.0f);
        func_00455288(380.0f, 355.0f, 0x784078FF, func_0045E850(0x2558), -1, 1.4f, 1.4f, 2, 0, 0x80000000UL, 0.0f, 0.0f);
    }
    libc_sprintf(score, D_00220970, D_00220960);
    scoreLength = libc_strlen(score);
    if (D_0022095C == 0) {
        func_00455288(170.0f, 350.0f, 0x78787878, score, scoreLength, 2.0f, 2.0f, 0, 0, 0x80000000UL, 0.0f, 0.0f);
        if (D_00220968 == 20) {
            D_00220968 = 0;
            D_0022095C = 1;
        } else {
            D_00220968++;
        }
    } else if (D_0022095C == 1) {
        t = D_00220968 / 30.0f;
        func_00455288(170.0f, t * 50.0f + 350.0f, ((s32)((1.0f - t) * 100.0f + 80.0f) << 24) | 0x787878, score, scoreLength,
                      2.0f - t * 0.5f, 2.0f - t * 0.5f, 0, 0, 0x80000000UL, 0.0f, 0.0f);
        if (D_00220968 == 30) {
            D_00220968 = 0;
            D_0022095C = 2;
        } else {
            D_00220968++;
        }
    } else {
        x = 100;
        if (D_00220964 / 10000 > 0) {
            func_004EDAC8(0, 170, 340, D_00220964 / 10000 + '0', 5);
            x = 120;
        }
        if (D_00220964 / 1000 > 0) {
            func_004EDAC8(1, x + 70, 340, D_00220964 % 10000 / 1000 + '0', 4);
            x += 20;
        }
        if (D_00220964 / 100 > 0) {
            func_004EDAC8(2, x + 70, 340, D_00220964 % 1000 / 100 + '0', 3);
            x += 20;
        }
        func_004EDAC8(3, x + 70, 340, D_00220964 % 100 / 10 + '0', 2);
        func_004EDAC8(4, x + 90, 340, D_00220964 % 10 + '0', 1);
        func_00455288(170.0f, 387.0f, 0x78787878, score, scoreLength, 1.5f, 1.5f, 0, 0, 0x80000000UL, 0.0f, 0.0f);
    }
    if (weapon == 8) {
        name = func_0045E850(0x34B2);
    } else {
        name = func_0045E850(0x1604);
    }
    func_00455288(85.0f, 355.0f, 0x784078FF, name, -1, 1.3f, 1.3f, 0, 0, 0x80000000UL, 0.0f, 0.0f);
}
