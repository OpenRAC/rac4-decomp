#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
typedef struct C { char _p0[0xBC]; s16 class_id; } C;
typedef struct B { char _p0[0x2B0]; C *f2B0; } B;
typedef struct A { char _p0[0x2EF0]; s32 f2EF0; B *f2EF4; } A;
typedef struct BotVars { char _p0[0x320]; s32 target; } BotVars;
typedef struct BotMoby { char _p0[0xAC]; BotVars *pvars; } BotMoby;
extern A *hero_pointers[10];
/* Returns 1 when the bot's target is the moby of a hero whose object at +0x2EF4 holds a moby of
   class 0x20AE at +0x2B0. */
s32 bot_target_is_in_vehicle(BotMoby *moby) {
    BotVars *vars = moby->pvars;
    s32 i;
    A **slot;
    A *hero;
    if (vars->target == 0) return 0;
    slot = hero_pointers;
    hero = *slot;
 for (i = 0; i < 10; i++) {
 if (hero != 0 && hero->f2EF0 == vars->target && hero->f2EF4 != 0 && hero->f2EF4->f2B0 != 0 && hero->f2EF4->f2B0->class_id == 0x20AE) return 1;
 slot++;
 hero = *slot;
 }
 return 0;
}
