/* cflags: @divpad */
#include "common.h"

typedef struct Score {
    s32 f0;
    s32 time;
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

extern Progress D_001F8878[];
extern Table D_002423A0;
extern s32 D_0021DE98;
s32 D_0021F218 = 0;
extern s32 func_0045D348(void);
extern s32 func_0046BB48(s16, f32, f32, f32, f32);

static inline f32 percent(s32 x) {
    return (f32)x / 100.0f;
}

s32 func_0046BA30(Obj *obj) {
    s32 r;

    if (func_0045D348() != 0) {
        return obj->id;
    }
    r = func_0046BB48(obj->id, (f32)D_001F8878[(D_0021DE98 - 1) % 20].scores[D_0021F218].time,
                      (f32)D_002423A0.best[D_0021F218].time, percent(D_002423A0.x408), percent(D_002423A0.x40C));
    D_001F8878[(D_0021DE98 - 1) % 20].scores[D_0021F218].time += r;
    return r;
}
