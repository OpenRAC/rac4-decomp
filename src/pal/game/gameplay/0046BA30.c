/* cflags: @divpad */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct Score {
    s32 experience;
    s32 bolts;
    s32 f8;
} Score;

typedef struct Progress {
    Score scores[64];
    s32 tail;
} Progress;

typedef struct Best {
    s32 f0;
    s32 time;
    s32 f8;
    s32 fC;
} Best;

typedef struct Table {
    Best best[64];
    s32 x400;
    s32 x404;
    s32 x408;
    s32 x40C;
} Table;

typedef struct Obj {
    u8 pad00[0xB4];
    s16 id;
} Obj;

extern Progress level_progress[];
extern Table D_002423A0;
extern s32 current_level;
s32 current_challenge_index = 0;
extern s32 func_0045D348(void);
extern s32 reward_apply_falloff(s16, f32, f32, f32, f32);

static inline f32 percent(s32 x) {
    return (f32)x / 100.0f;
}

/* Returns the bolts an object is worth: its value at +0xB4, reduced once the current challenge
   has already paid out, and adds it to that challenge's total. In challenge mode returns the
   full value. */
s32 func_0046BA30(Obj *moby) {
    s32 bolts;

    if (func_0045D348() != 0) {
        return moby->id;
    }
    bolts = reward_apply_falloff(moby->id, (f32)level_progress[(current_level - 1) % 20].scores[current_challenge_index].bolts,
                      (f32)D_002423A0.best[current_challenge_index].time, percent(D_002423A0.x408), percent(D_002423A0.x40C));
    level_progress[(current_level - 1) % 20].scores[current_challenge_index].bolts += bolts;
    return bolts;
}
