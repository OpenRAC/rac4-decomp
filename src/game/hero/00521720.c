#include "common.h"

typedef struct HeroMethods HeroMethods;
typedef struct Hero Hero;
struct HeroMethods {
    char _p0[0x3C];
    void (*f3C)(Hero *, s32, s32, s32, s32);
};
struct Hero {
    char _p0[0x14];
    HeroMethods *f14;
    char _p18[0x2D8];
    s32 f2F0;
    char _p2F4[0x300];
    s16 f5F4;
    char _p5F6[0x14EA];
    s32 f1AE0;
    char _p1AE4[0x141C];
    s32 f2F00;
    char _p2F04[0xC];
    s32 f2F10;
};

s32 func_0048F878(s32, s32, void *, s32);
s32 func_004908D0(s32, s32);
s32 func_00515718(Hero *);
void func_00521078(Hero *);

/* If the button that stands for 0x40 was pressed within the given number of frames, switches the
   hero to state 7 (probably a jump) if check_only is zero and the value at 0x2F0 is set. Returns
   1 when it switches, 0 otherwise. */
s32 func_00521720(Hero *hero, s32 window_frames, s32 check_only)
{
    s32 pad[8];
    s32 buf[4];
    s32 v;

    if (func_0048F878(func_004908D0(0x40, hero->f2F10), window_frames, buf, hero->f2F00) == 0) {
        return 0;
    }
    func_00521078(hero);
    func_004908D0(8, hero->f2F10);
    if (hero->f5F4 == 0) {
        v = hero->f1AE0;
        if (v == 1 && func_0048F878(0x28, 2, 0, hero->f2F00) != 0 && func_00515718(hero) != v) {
            func_00515718(hero);
        }
    }
    if (check_only == 0) {
        if (hero->f2F0 != 0) {
            hero->f14->f3C(hero, 7, 1, 0, 1);
            return 1;
        }
        return 0;
    }
    return 0;
}
