#include "common.h"

typedef struct {
    u8 pad0[0x2F10];
    s32 pick;
} PickState;

typedef struct {
    u8 pad0[0x1BC];
    s32 seed;
} SeedState;

extern SeedState *D_0021DFE8;
extern void func_0011A518(void *, s32, s32);
extern void *func_001633C0(s32);
extern s32 func_00471320(s32);

s32 func_FB_00544408(PickState *state, s32 *items, s32 itemCount)
{
    s32 ids[64];
    s32 used[64];
    s32 count = 0;
    s32 limit;
    s32 round;
    s32 pick;
    s32 tries;
    s32 index;
    s32 n;
    s32 i;

    func_0011A518(ids, -1, sizeof(ids));
    func_0011A518(used, 0, sizeof(used));
    for (n = 0; n < itemCount; n++) {
        if (items[n] != -1) {
            ids[count++] = items[n];
        }
    }
    limit = 0;
    func_001633C0(D_0021DFE8->seed);
    for (round = 0; round < 10; round++) {
        pick = -1;
        while (pick == -1) {
            for (tries = 0; tries < 8; tries++) {
                i = func_00471320(count);
                if (used[i] <= limit) {
                    pick = ids[i];
                    used[i]++;
                    break;
                }
            }
            if (pick == -1) {
                index = i;
                for (i++; i < count; i++) {
                    if (used[i] <= limit) {
                        pick = ids[i];
                        used[i]++;
                        break;
                    }
                }
                if (pick == -1) {
                    for (i = 0; i < index; i++) {
                        if (used[i] <= limit) {
                            pick = ids[i];
                            used[i]++;
                            break;
                        }
                    }
                }
            }
            if (pick == -1) {
                limit++;
                if (limit >= 4) {
                    break;
                }
            }
        }
        if (pick == -1) {
            i = func_00471320(count);
            pick = ids[i];
            used[i]++;
        }
        if (round == state->pick) {
            break;
        }
    }
    return pick;
}
