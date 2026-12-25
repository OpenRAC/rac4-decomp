#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct Score {
    s32 f0;
    s32 time;
    u8 f8;
    u8 completions;
    u8 best_difficulty;
    u8 fB;
} Score;

typedef struct Progress {
    Score scores[64];
    s32 tail;
} Progress;

typedef struct Vars {
    s32 x0;
} Vars;

typedef struct Moby {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x8B];
    Vars *vars;
    u8 padB0[0xE];
    u8 xBE;
} Moby;

extern u8 *D_00222694;
extern s32 current_level;
extern s32 D_0021EA98;
extern s32 game_difficulty;
extern s32 D_0021E7B4;
extern s32 game_state;
extern s32 D_0021E6C4;
extern u8 D_0021DD2C;
extern Progress level_progress[];
extern s32 D_0023FF40[];

extern void func_L15_004EC258(Moby *);
extern void func_0046B4C0(void);
extern void challenge_progress_refresh(void);
extern void moby_set_state(void *, s32, s32);
extern s32 func_0044B080(f32);
extern void func_0045C850(void *, s32);
extern s32 popup_queue_show_next(void *);
extern void func_0047F568(s32, s32, s32, s32, s32);
extern void func_0045C598(s32, s32, void (*)());
extern void func_L15_004EC280();
extern void func_L01_005D73D0(s32, s32);

static inline s32 first_time(Moby *m) {
    s32 f = m->xBE;

    if ((f ^ 1) & 1) {
        m->xBE = f | 1;
        return 1;
    }
    return 0;
}

/* Once the watched moby is flagged, counts a completion of the current level in its progress
   record with the difficulty, then steps through popups and a state change before loading an
   overlay. */
void func_L15_004EBF30(Moby *moby) {
    Vars *pvars;
    s32 difficulty_rank;

    if (moby->state == 0) {
        func_L15_004EC258(moby);
    }
    pvars = moby->vars;
    switch (moby->state) {
    case 1:
        if (!((D_00222694 + (pvars->x0 << 8))[0xBE] & 4)) {
            break;
        }
        func_0046B4C0();
        if (level_progress[(current_level - 1) % 20].scores[D_0021EA98].completions < 0xFF) {
            level_progress[(current_level - 1) % 20].scores[D_0021EA98].completions++;
        }
        difficulty_rank = game_difficulty + 1;
        if (level_progress[(current_level - 1) % 20].scores[D_0021EA98].best_difficulty < difficulty_rank) {
            level_progress[(current_level - 1) % 20].scores[D_0021EA98].best_difficulty = difficulty_rank;
        }
        challenge_progress_refresh();
        moby_set_state(moby, 2, -1);
        D_0021E7B4 = 1;
        break;
    case 2:
        if (func_0044B080(0.033333335f) != 0) {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        if (first_time(moby)) {
            func_0045C850(D_0023FF40, 0x15);
        }
        if (popup_queue_show_next(D_0023FF40) == 0) {
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4:
        if (first_time(moby)) {
            func_0047F568(9, 1, 0, 0, 0);
        }
        if (game_state != 9 && D_0021E6C4 != 9) {
            moby_set_state(moby, 5, -1);
        }
        break;
    case 5:
        if (first_time(moby)) {
            func_0045C850(D_0023FF40, 0x16);
        }
        if (popup_queue_show_next(D_0023FF40) == 0) {
            moby_set_state(moby, 6, -1);
        }
        break;
    case 6:
        if (game_state == 0 && D_0021E6C4 == -2 && D_0021DD2C == 0) {
            func_0045C598(0x582, 3, func_L15_004EC280);
        }
        break;
    case 7:
        if (game_state == 0 && D_0021E6C4 == -2 && D_0021DD2C == 0) {
            func_L01_005D73D0(0, 8);
        }
        break;
    }
}
