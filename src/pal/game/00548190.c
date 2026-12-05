/* cflags: @divpad */
#include "common.h"
#include "pal/profile_001721E0.h"

typedef struct Player {
    u8 pad00[0xA];
    s8 busy;
    u8 pad0B[0x20];
    u8 rate;
} Player;

typedef struct Timer {
    s32 id;
    s32 pad04;
    s32 last;
    s32 kind;
} Timer;

typedef struct Stats {
    u8 pad000[0x580];
    s16 counts[10];
    u8 pad594[0x624 - 0x594];
    f32 accum[10];
} Stats;

extern Player *D_0021E078;
extern Timer D_00355080[];
extern Stats D_00354630;

void func_00548190(void) {
    Player *pl;
    f32 unit;
    s32 i;
    s16 q;
    s32 now;

    pl = D_0021E078;
    if (pl->busy != 0) {
        return;
    }
    unit = pl->rate;
    if (unit <= 0.0f) {
        return;
    }
    unit *= 1000.0f;
    for (i = 0; i < 16; i++) {
        if (D_00355080[i].id != -1 && D_00355080[i].kind != 10) {
            now = D_001721E0.region20.words.f218;
            D_00354630.accum[D_00355080[i].kind] += (f32)(now - D_00355080[i].last);
            D_00355080[i].last = now;
        }
    }
    for (i = 0; i < 10; i++) {
        if (unit < D_00354630.accum[i]) {
            q = D_00354630.accum[i] / unit;
            D_00354630.counts[i] += q;
            D_00354630.accum[i] -= q * unit;
        }
    }
}
