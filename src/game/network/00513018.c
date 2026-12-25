#include "common.h"
#include "names/game.h"

typedef unsigned int u128 __attribute__((mode(TI)));

extern void copy_aligned(void *, const void *, u32);
extern s32 func_00525190(void *hero);

/* Copies the hero's orientation, position, velocity, states and other values into the state
   record at 0x2EFC. */
void func_00513018(char *hero)
{
    char *record = *(char **)(hero + 0x2EFC);
    char *state = record + 0x150;

    *(u128 *)(record + 0x150) = *(u128 *)(hero + 0x20);
    *(u128 *)(state + 0x10) = *(u128 *)(hero + 0x30);
    *(u128 *)(state + 0x20) = *(u128 *)(hero + 0x40);
    *(u128 *)(state + 0x30) = *(u128 *)(hero + 0x50);
    *(u128 *)(record + 0x190) = *(u128 *)(hero + 0xA0);
    *(u128 *)(record + 0x1A0) = *(u128 *)(hero + 0xB0);
    *(u128 *)(record + 0x1B0) = *(u128 *)(hero + 0xF0);
    *(u128 *)(record + 0x1C0) = *(u128 *)(hero + 0x190);
    *(u128 *)(record + 0x1D0) = *(u128 *)(hero + 0x270);
    *(u128 *)(record + 0x1E0) = *(u128 *)(hero + 0x1D90);
    *(u128 *)(record + 0x1F0) = *(u128 *)(hero + 0xD0);
    *(u128 *)(record + 0x230) = *(u128 *)(hero + 0x19A0);
    copy_aligned(record + 0x200, hero + 0x1970, 0x30);
    *(s32 *)(state + 0xF0) = *(s32 *)(hero + 0x2EF0);
    *(s32 *)(state + 0xF4) = (*(s32 (**)(void *))(*(char **)(hero + 0x14) + 0x48))(hero);
    *(s32 *)(state + 0xF8) = *(s32 *)(hero + 0x2EC);
    *(s32 *)(state + 0xFC) = *(s32 *)(hero + 0x2DDC);
    if (*(s32 *)(hero + 0x25CC) == 0x99 && *(s32 *)(hero + 0x25D8) == 0x76)
        *(s32 *)(state + 0x100) = *(s32 *)(hero + 0x25D8);
    else
        *(s32 *)(state + 0x100) = *(s32 *)(hero + 0x25CC);
    *(s32 *)(state + 0x104) = *(s32 *)(hero + 0x25D4);
    *(s32 *)(state + 0x108) = *(s32 *)(hero + 0x25D8);
    *(f32 *)(state + 0x10C) = *(f32 *)(hero + 0x1B0);
    *(f32 *)(state + 0x110) = *(f32 *)(hero + 0x1B4);
    *(f32 *)(state + 0x114) = *(f32 *)(hero + 0x2CC);
    *(f32 *)(state + 0x118) = *(f32 *)(hero + 0x2E0);
    *(s32 *)(state + 0x11C) = *(s32 *)(hero + 0x2F0);
    *(u16 *)(state + 0x120) = *(u16 *)(hero + 0x2FC);
    *(u16 *)(state + 0x122) = *(u16 *)(hero + 0x2FE);
    *(u16 *)(state + 0x124) = *(u16 *)(hero + 0x2F8);
    *(u16 *)(state + 0x126) = *(u16 *)(hero + 0x5F4);
    *(u16 *)(state + 0x128) = *(u16 *)(hero + 0x1D1E);
    *(u8 *)(state + 0x12A) = *(u8 *)(hero + 0x1D0E);
    if (*(s32 *)(hero + 0x25CC) != 0x31)
        *(u8 *)(state + 0x12B) = 0;
    *(u8 *)(state + 0x12C) = 1;
    *(u8 *)(state + 0x133) = *(u8 *)(hero + 0x266A);
    *(u8 *)(state + 0x12D) = func_00525190(hero);
    *(u8 *)(state + 0x12E) = *(u8 *)(hero + 0x435);
    *(u8 *)(state + 0x12F) = *(u8 *)(hero + 0x439);
    *(u8 *)(state + 0x130) = *(u8 *)(hero + 0x436);
    *(u8 *)(state + 0x131) = *(u8 *)(hero + 0x43A);
    *(u8 *)(state + 0x132) = *(u8 *)(hero + 0x434);
    *(s32 *)(state + 0x134) = *(s32 *)(hero + 0x2F00);
    *(s32 *)(state + 0x144) = *(s16 *)(hero + 0x3D8);
    *(f32 *)(state + 0x148) = *(f32 *)(hero + 0x1DC4);
    if (*(s32 *)(hero + 0x25D4) == 0xE) {
        *(s32 *)(state + 0x138) = *(s32 *)(hero + 0x1ED4);
        *(f32 *)(state + 0x13C) = *(f32 *)(hero + 0x1EEC);
        *(f32 *)(state + 0x140) = *(f32 *)(hero + 0x1EE0);
    }
    if (*(s32 *)(hero + 0x25D4) == 0xD && *(s32 *)(hero + 0x1AE0) == 0 && *(s32 *)(hero + 0x1EA4) != 0)
        *(s32 *)(state + 0x138) = *(s32 *)(hero + 0x1EA4);
    if (*(s32 *)(hero + 0x25D4) == 0x1A) {
        *(s32 *)(state + 0x150) = *(s32 *)(hero + 0x560);
        *(s32 *)(state + 0x14C) = *(s32 *)(hero + 0x570);
    } else if (*(s32 *)(hero + 0x25D4) == 0xF) {
        *(s32 *)(state + 0x150) = *(s32 *)(hero + 0x4A0);
        *(s32 *)(state + 0x14C) = *(s32 *)(hero + 0x4B0);
    } else {
        *(s32 *)(state + 0x150) = 0;
        *(s32 *)(state + 0x14C) = 0;
    }
}
