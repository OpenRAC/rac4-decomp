/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_00526DC0(s32 a0, s32 a1);
void func_00526FD8(s32 a0, s32 a1, s32 a2);

/* Queues the first-time hint messages that belong to weapons 8, 0x11 and 5 when one of them is
   given; the pairs 0xD/0xE, 0x1E/0x1F and 0x26/0x27 are offered on every call. */
void func_00522A30(s32 hero, s32 weapon_id) {
    if (weapon_id == 8) {
        if (func_00526DC0(hero, 0xD) == 0) {
            func_00526DC0(hero, 0xE);
        }
    }
    func_00526FD8(hero, 0xD, 0xE);
    if ((weapon_id == 0x11) && (func_00526DC0(hero, 0x1E) == 0)) {
        func_00526DC0(hero, 0x1F);
    }
    func_00526FD8(hero, 0x1E, 0x1F);
    if ((weapon_id == 5) && (func_00526DC0(hero, 0x26) == 0)) {
        func_00526DC0(hero, 0x27);
    }
    func_00526FD8(hero, 0x26, 0x27);
}
