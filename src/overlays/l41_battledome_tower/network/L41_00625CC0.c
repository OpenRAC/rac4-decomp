/* cflags: @divpad -ffast-math */
#include "common.h"
#include "names/resident_data.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef struct {
    s32 active;
    s32 start;
    s32 x8;
    s32 xC;
} HoldRecord;

typedef struct {
    u8 pad0[0x4CC];
    f32 current[10];
    f32 total[10];
} HoldScore;

typedef struct {
    u8 pad0[0x1D];
    u8 x1D;
} GameOptions;

extern void *D_00344C38[];
extern HoldRecord D_0036E150[];
extern HoldScore D_0036D600;
extern GameOptions *match_rules;
extern void func_00546D90(s32);

/* Adds the time since the player's record started (ms to s) to both hold times, limits them to the
 * configured length, and clears the record. */
void func_L41_00625CC0(s32 player, s32 now)
{
    f32 msPerSecond;
    f32 elapsed;

    if (D_00344C38[player] == NULL) {
        return;
    }
    if (D_0036E150[player].active <= 0) {
        return;
    }
    msPerSecond = 1000.0f;
    elapsed = now - D_0036E150[player].start;
    D_0036D600.total[player] += elapsed / msPerSecond;
    D_0036D600.current[player] = D_0036D600.total[player];
    if (match_rules->x1D != 0) {
        f32 limit = match_rules->x1D * 30.0f;

        D_0036D600.total[player] = MAX(MIN(limit, D_0036D600.total[player]), 0.0f);
        D_0036D600.current[player] = MAX(MIN(limit, D_0036D600.current[player]), 0.0f);
    }
    func_00546D90(player);
    D_0036E150[player].x8 = 0;
    D_0036E150[player].xC = 0;
    D_0036E150[player].active = 0;
}
