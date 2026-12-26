#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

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

extern Offer mission_board_offers[42];
extern Slot message_records[];
extern s32 player_dread_points[];
extern s32 play_time_frames;

extern s32 message_voice_play_once(s16, s16);
extern s32 rand_below_pal(s32);

/* Posts the offers of a board: first the new ones, then one at random of the group that fits the
   number of jobs done, taken from those whose slots have been idle long enough. */
void mission_board_post_offers(Board *board, s32 done) {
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
        if (player_dread_points[0] >= 15000) {
            group = 2;
        }
    }
    for (i = 0; i < 42; i++) {
        if (mission_board_offers[i].tier == 0 && message_records[mission_board_offers[i].first].pending == 0) {
            message_voice_play_once(mission_board_offers[i].first, mission_board_offers[i].second);
            state->ready = 1;
        }
    }
    count = 0;
    for (j = 0; j < 42; j++) {
        if (mission_board_offers[j].tier == 2 && mission_board_offers[j].group == group) {
            if (message_records[mission_board_offers[j].second].pending == 0
                || (u32)(play_time_frames - message_records[mission_board_offers[j].second].time) >= 0xBB8) {
                message_records[mission_board_offers[j].second].pending = 0;
                list[count++] = j;
            }
        }
    }
    if (count == 0) {
        for (k = 0; k < 42; k++) {
            if (mission_board_offers[k].tier == 2 && mission_board_offers[k].group == group) {
                list[count++] = k;
                message_records[mission_board_offers[k].second].pending = 0;
            }
        }
    }
    if (count != 0) {
        i = rand_below_pal(count);
        message_voice_play_once(mission_board_offers[list[i]].first, mission_board_offers[list[i]].second);
        state->ready = 1;
    }
}
