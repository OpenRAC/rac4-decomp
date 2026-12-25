#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    s32 first;
    s32 second;
    u8 tier;
    u8 group;
    u8 pad[2];
} Offer;

typedef struct {
    u16 pending;
    u8 pad2[2];
    s32 time;
    s32 pad8;
} Slot;

typedef struct {
    u8 pad0[0xC];
    s32 ready;
} State;

typedef struct {
    u8 pad0[0xAC];
    State *state;
} Board;

extern Offer D_003AC180[42];
extern Slot message_records[];
extern s32 player_bolts[];
extern s32 D_0021DA70;

extern s32 func_0045DC60(s16, s16);
extern s32 rand_below(s32);

/* Posts the offers of a board: first the new ones, then one at random of the group that fits the
   number of jobs done, taken from those whose slots have been idle long enough. */
void func_L01_005154E0(Board *board, s32 done) {
    s32 list[42];
    State *state = board->state;
    s32 group;
    s32 i;
    s32 j;
    s32 k;
    s32 count;

    if (done == 0) {
        group = 6;
    } else if (done < 3) {
        group = 5;
    } else if (done < 7) {
        group = 4;
    } else if (done < 12) {
        group = 3;
    } else {
        group = 1;
        if (player_bolts[0] >= 15000) {
            group = 2;
        }
    }
    for (i = 0; i < 42; i++) {
        if (D_003AC180[i].tier == 0 && message_records[D_003AC180[i].first].pending == 0) {
            func_0045DC60(D_003AC180[i].first, D_003AC180[i].second);
            state->ready = 1;
        }
    }
    count = 0;
    for (j = 0; j < 42; j++) {
        if (D_003AC180[j].tier == 2 && D_003AC180[j].group == group) {
            if (message_records[D_003AC180[j].second].pending == 0
                || (u32)(D_0021DA70 - message_records[D_003AC180[j].second].time) >= 0xE10) {
                message_records[D_003AC180[j].second].pending = 0;
                list[count++] = j;
            }
        }
    }
    if (count == 0) {
        for (k = 0; k < 42; k++) {
            if (D_003AC180[k].tier == 2 && D_003AC180[k].group == group) {
                list[count++] = k;
                message_records[D_003AC180[k].second].pending = 0;
            }
        }
    }
    if (count != 0) {
        i = rand_below(count);
        func_0045DC60(D_003AC180[list[i]].first, D_003AC180[list[i]].second);
        state->ready = 1;
    }
}
