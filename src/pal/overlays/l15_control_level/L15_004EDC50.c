#include "common.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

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

extern u8 *D_00222794;
extern s32 current_level;
extern s32 D_0021EB18;
extern s32 game_difficulty;
extern s32 D_0021E834;
extern s32 D_0021DE3C;
extern s32 D_0021E744;
extern u8 game_state;
extern Progress level_progress[];
extern s32 D_00240040[];

extern void func_L15_004EDF78(Moby *);
extern void func_0046BD80(void);
extern void challenge_progress_refresh(void);
extern void func_00474368(void *, s32, s32);
extern s32 func_0044B728(f32);
extern void func_0045D048(void *, s32);
extern s32 func_0045D188(void *);
extern void func_0047FEB0(s32, s32, s32, s32, s32);
extern void func_0045CD90(s32, s32, void (*)());
extern void func_L15_004EDFA0();
extern void func_L01_005DBE80(s32, s32);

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
void func_L15_004EDC50(Moby *moby) {
    Vars *pvars;
    s32 difficulty_rank;

    if (moby->state == 0) {
        func_L15_004EDF78(moby);
    }
    pvars = moby->vars;
    switch (moby->state) {
    case 1:
        if (!((D_00222794 + (pvars->x0 << 8))[0xBE] & 4)) {
            break;
        }
        func_0046BD80();
        if (level_progress[(current_level - 1) % 20].scores[D_0021EB18].completions < 0xFF) {
            level_progress[(current_level - 1) % 20].scores[D_0021EB18].completions++;
        }
        difficulty_rank = game_difficulty + 1;
        if (level_progress[(current_level - 1) % 20].scores[D_0021EB18].best_difficulty < difficulty_rank) {
            level_progress[(current_level - 1) % 20].scores[D_0021EB18].best_difficulty = difficulty_rank;
        }
        challenge_progress_refresh();
        func_00474368(moby, 2, -1);
        D_0021E834 = 1;
        break;
    case 2:
        if (func_0044B728(0.033333335f) != 0) {
            func_00474368(moby, 3, -1);
        }
        break;
    case 3:
        if (first_time(moby)) {
            func_0045D048(D_00240040, 0x15);
        }
        if (func_0045D188(D_00240040) == 0) {
            func_00474368(moby, 4, -1);
        }
        break;
    case 4:
        if (first_time(moby)) {
            func_0047FEB0(9, 1, 0, 0, 0);
        }
        if (D_0021DE3C != 9 && D_0021E744 != 9) {
            func_00474368(moby, 5, -1);
        }
        break;
    case 5:
        if (first_time(moby)) {
            func_0045D048(D_00240040, 0x16);
        }
        if (func_0045D188(D_00240040) == 0) {
            func_00474368(moby, 6, -1);
        }
        break;
    case 6:
        if (D_0021DE3C == 0 && D_0021E744 == -2 && game_state == 0) {
            func_0045CD90(0x582, 3, func_L15_004EDFA0);
        }
        break;
    case 7:
        if (D_0021DE3C == 0 && D_0021E744 == -2 && game_state == 0) {
            func_L01_005DBE80(0, 8);
        }
        break;
    }
}
