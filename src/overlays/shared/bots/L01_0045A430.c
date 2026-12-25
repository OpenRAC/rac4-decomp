#include "common.h"
#include "names/level_01.h"
typedef struct C { char _p0[0xBC]; s16 fBC; } C;
typedef struct B { char _p0[0x2B0]; C *f2B0; } B;
typedef struct A { char _p0[0x2EF0]; s32 f2EF0; B *f2EF4; } A;
typedef struct BotVars { char _p0[0x320]; s32 f320; } BotVars;
typedef struct BotMoby { char _p0[0xAC]; BotVars *fAC; } BotMoby;
extern A *hero_pointers[10];
/* Returns 1 when the bot's target is the moby of a hero whose object at +0x2EF4 holds a moby of
   class 0x20AE at +0x2B0. */
s32 func_L01_0045A430(BotMoby *moby) {
    BotVars *vars = moby->fAC;
    s32 i;
    A **slot;
    A *hero;
    if (vars->f320 == 0) return 0;
    slot = hero_pointers;
    hero = *slot;
 for (i = 0; i < 10; i++) {
 if (hero != 0 && hero->f2EF0 == vars->f320 && hero->f2EF4 != 0 && hero->f2EF4->f2B0 != 0 && hero->f2EF4->f2B0->fBC == 0x20AE) return 1;
 slot++;
 hero = *slot;
 }
 return 0;
}
