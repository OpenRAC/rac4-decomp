#include "common.h"
#include "names/levels.h"

// Clear pvar+0x38 and +0x40 and the two words +0x2E08/+0x2E38 of the object at pvar+0x48.

typedef struct LessonPlayer {
    char _p0[0x2E08];
    s32 f2E08;
    char _p2E0C[0x2E38 - 0x2E0C];
    s32 f2E38;
} LessonPlayer;

typedef struct LessonVars {
    char _p0[0x38];
    s32 f38;
    char _p3C[0x40 - 0x3C];
    s16 f40;
    char _p42[0x48 - 0x42];
    LessonPlayer *player;
} LessonVars;

typedef struct LessonMoby {
    char _p0[0xAC];
    LessonVars *pvars;
} LessonMoby;

/* Clears two of the lesson's timers and the words at +0x2E08 and +0x2E38 of its player. */
void lesson_reset_step_timers(LessonMoby *moby) {
    LessonVars *vars = moby->pvars;

    vars->f40 = 0;
    vars->player->f2E38 = 0;
    vars->player->f2E08 = 0;
    vars->f38 = 0;
}
