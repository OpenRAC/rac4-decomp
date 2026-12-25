#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct CommentLine {
    s32 message_ids[2];
    f32 chance;
    u8 unlock_rule;
    u8 event;
    u8 padE[2];
    s32 repeat_delay_seconds;
    s32 record_id;
    s32 f18;
} CommentLine;

typedef struct Stat {
    u16 f0;
    u8 pad2[2];
    u32 f4;
    u8 pad8[4];
} Stat;

typedef struct Level {
    f32 f0;
    u8 pad4[0x20];
} Level;

typedef struct Moby {
    u8 pad0[0xBC];
    s16 fBC;
} Moby;

typedef struct Vehicle {
    u8 pad0[0x2B0];
    Moby *f2B0;
} Vehicle;

typedef struct Pad {
    u8 pad0[0x1A0];
    union {
        u64 all;
        s32 word[2];
    } f1A0;
} Pad;

typedef struct Player {
    u8 pad0[0x2318];
    s32 f2318;
    u8 pad231C[0x26E4 - 0x231C];
    s32 f26E4;
    u8 pad26E8[0x2E20 - 0x26E8];
    f32 health;
    u8 pad2E24[0x2EF4 - 0x2E24];
    Vehicle *f2EF4;
    u8 pad2EF8[8];
    Pad *f2F00;
    u8 pad2F04[0x20];
    f32 max_health;
} Player;

typedef struct Squad {
    u8 pad0[0x1D0];
    Moby *f1D0[4];
} Squad;

typedef struct State {
    s32 pause_timer;
    s32 current_line;
    s32 quiet_count;
    u8 fC;
    u8 fD;
    u8 fE;
    u8 fF;
    u8 f10;
    u8 f11;
    s16 f12;
    s32 f14;
    f32 last_health[2];
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
    s32 health_pause_timer;
} State;

typedef struct Announcer {
    u8 pad0[0xAC];
    State *fAC;
} Announcer;

extern s32 message_request(s16, s16, s16, s32, f32, f32, f32, f32);
extern s32 timer_tick(s32 *);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 *func_00476690(void *);
extern Squad *func_0047D4E8(void);
extern s32 func_0054A7E0(s32, s32);
extern s32 tracked_moby_slot_is_free(s32);
extern Stat message_records[];
extern u8 D_001F89CD[];
extern u8 D_001F8DF4[];
extern u8 D_001F93FC[];
extern u8 D_001F9D08[];
extern u8 D_001FA00C[];
extern u32 D_0021DA70;
extern s32 game_difficulty;
extern s32 D_0021EBDC;
extern Player *hero_pointers[];
extern CommentLine announcer_comment_lines[];
extern Level D_L01_003BD3CC[];

static __inline__ s32 flag(s32 flags, s32 bit) {
    return (flags >> bit) & 1;
}

/* Collects the comments whose event has happened and that have not been heard lately, plays one of them at random and sets the pauses until the next. */
void func_L01_0049A9C0(Announcer *announcer) {
    s32 candidates[84];
    State *state = announcer->fAC;
    s32 candidate_count = 0;
    s32 i;

    state->current_line = -1;
    timer_tick(&state->pause_timer);
    timer_tick(&state->health_pause_timer);
    for (i = 0; i < 81; i++) {
        u8 ok;
        u8 quiet;
        u8 quiet2;

        if (message_records[announcer_comment_lines[i].record_id].f0 != 0 &&
            D_0021DA70 - message_records[announcer_comment_lines[i].record_id].f4 < (s32)((f32)announcer_comment_lines[i].repeat_delay_seconds * 60.0f)) {
            continue;
        }
        ok = 0;
        quiet = state->pause_timer <= 0;
        quiet2 = state->health_pause_timer <= 0;
        switch (announcer_comment_lines[i].event) {
        case 0:
            ok = quiet;
            break;
        case 1:
            ok = state->quiet_count >= 26 && quiet2;
            break;
        case 2: {
            s32 j;
            Player *player;

            for (j = 0, player = hero_pointers[0]; j < 10; player = hero_pointers[++j]) {
                if (player != NULL &&
                    state->last_health[j] - player->health > player->max_health * (D_L01_003BD3CC[game_difficulty].f0 * 0.1f)) {
                    ok = quiet2;
                }
            }
            break;
        }
        case 3: {
            s32 j;
            Player *player;

            for (j = 0, player = hero_pointers[0]; j < 10; player = hero_pointers[++j]) {
                if (player != NULL && state->pause_timer <= 0 && player->health / player->max_health < 0.15f && player->health > 0.0f) {
                    ok = 1;
                }
            }
            if (ok) {
                if (state->fD) {
                    ok = 0;
                } else {
                    state->fD = 1;
                }
            } else if (state->fD) {
                state->fD = 0;
            }
            break;
        }
        case 5: {
            s32 any;
            s32 j;

            ok = 1;
            any = 0;
            for (j = 0; j < 4; j++) {
                Moby *moby = func_0047D4E8()->f1D0[j];

                if (moby != NULL) {
                    f32 *health = func_00476690(moby);

                    any = 1;
                    if (health != NULL && *health > 0.0f) {
                        ok = 0;
                    }
                }
            }
            if (!any) {
                ok = 0;
            }
            if (ok) {
                if (state->fE) {
                    ok = 0;
                } else {
                    state->fE = 1;
                }
            } else if (state->fE) {
                state->fE = 0;
            }
            break;
        }
        case 6:
            ok = D_0021EBDC == 1;
            if (ok) {
                if (state->f11) {
                    ok = 0;
                } else {
                    state->f11 = 1;
                }
            } else if (state->f11) {
                state->f11 = 0;
            }
            break;
        case 7: {
            s32 j;
            Player *player;

            for (j = 0, player = hero_pointers[0]; j < 10; player = hero_pointers[++j]) {
                if (player != NULL && state->quiet_count >= 26 && func_0054A7E0(player->f26E4, player->f2318) == 1) {
                    s32 k;

                    ok = 1;
                    for (k = 0; k < 30; k++) {
                        if (tracked_moby_slot_is_free(k)) {
                            ok = 0;
                            break;
                        }
                    }
                }
            }
            break;
        }
        case 8: {
            s32 j;
            Player *player;

            for (j = 0, player = hero_pointers[0]; j < 10; player = hero_pointers[++j]) {
                if (player != NULL && player->f2EF4 != NULL && player->f2EF4->f2B0 != NULL && player->f2EF4->f2B0->fBC == 0x2038) {
                    ok = 1;
                }
            }
            if (state->fF == 0 && ok) {
                state->f24++;
            } else {
                state->f24 = 0;
            }
            if (ok) {
                if (state->fF || state->f24 < 600) {
                    ok = 0;
                } else {
                    state->fF = 1;
                }
            } else if (state->fF) {
                state->fF = 0;
            }
            break;
        }
        case 9: {
            u8 was = state->fF;
            s32 j;
            Player *player;

            for (j = 0, player = hero_pointers[0]; j < 10; player = hero_pointers[++j]) {
                if (player != NULL && player->f2EF4 != NULL && player->f2EF4->f2B0 != NULL && player->f2EF4->f2B0->fBC == 0x2064) {
                    ok = 1;
                }
            }
            if (was == 0 && ok) {
                state->f28++;
            } else {
                state->f28 = 0;
            }
            if (ok) {
                if (state->f10 == 0 && state->f28 >= 600) {
                    state->f10 = 1;
                } else {
                    ok = 0;
                }
            } else if (state->f10) {
                state->f10 = 0;
            }
            break;
        }
        case 10: {
            s32 j;
            Player *player;

            for (j = 0, player = hero_pointers[0]; j < 10; player = hero_pointers[++j]) {
                if (player != NULL) {
                    if ((player->f2F00->f1A0.word[1] & 0x80) && player->f2318 == 1 && quiet) {
                        if (++state->f12 >= 10) {
                            ok = 1;
                        }
                    } else {
                        state->f12--;
                    }
                }
            }
            break;
        }
        case 11: {
            s32 j;
            Player *player;

            for (j = 0, player = hero_pointers[0]; j < 10; player = hero_pointers[++j]) {
                if (player != NULL) {
                    if ((player->f2F00->f1A0.all & 0x2800000000) && player->f2318 == 2 && quiet) {
                        if (++state->f14 >= 240) {
                            ok = 1;
                        }
                    } else {
                        state->f14 = 0;
                    }
                }
            }
            break;
        }
        case 12: {
            s32 j;
            Player *player;

            ok = quiet;
            for (j = 0, player = hero_pointers[0]; j < 10; player = hero_pointers[++j]) {
                if (player != NULL && player->f2EF4 != NULL && player->f2EF4->f2B0 != NULL) {
                    ok = 0;
                }
            }
            break;
        }
        }

        switch (announcer_comment_lines[i].unlock_rule) {
        case 1:
            if (D_001F89CD[0]) {
                ok = 0;
            }
            break;
        case 2:
            if (!flag(D_001FA00C[0], 2)) {
                ok = 0;
            }
            break;
        case 3:
            ok = (announcer_comment_lines[i].record_id == 0 || message_records[announcer_comment_lines[i].record_id].f0 == 0) ? ok : 0;
            break;
        case 4:
            ok = ((announcer_comment_lines[i].record_id == 0 || message_records[announcer_comment_lines[i].record_id].f0 == 0) && !flag(D_001F8DF4[0], 3)) ? ok : 0;
            break;
        case 5:
            ok = ((announcer_comment_lines[i].record_id == 0 || message_records[announcer_comment_lines[i].record_id].f0 == 0) && flag(D_001F9D08[0], 2)) ? ok : 0;
            break;
        case 6:
            if (announcer_comment_lines[i].f18) {
                ok = 0;
            }
            break;
        case 7:
            ok = ((announcer_comment_lines[i].record_id == 0 || message_records[announcer_comment_lines[i].record_id].f0 == 0) && flag(D_001F93FC[0], 3)) ? ok : 0;
            break;
        }
        if (ok) {
            candidates[candidate_count++] = i;
        }
    }

    if (candidate_count > 0) {
        f32 roll = rand_range(0.0f, (f32)candidate_count);
        s32 k = (s32)roll;
        s32 pick = candidates[k];

        if (!(roll - (f32)k > announcer_comment_lines[pick].chance)) {
            s32 event;
            s32 slot;

            state->current_line = pick;
            for (slot = 0; slot < 2; slot++) {
                if (announcer_comment_lines[state->current_line].message_ids[slot] != -1) {
                    message_request(announcer_comment_lines[state->current_line].message_ids[slot], slot == 0 ? announcer_comment_lines[state->current_line].record_id : -1, 3, 0,
                                  0.0f, 1.0f, 0.0f, 64.0f);
                }
            }
            event = announcer_comment_lines[state->current_line].event;
            if (state->current_line != -1 && (event == 1 || event == 7 || event == 10 || event == 11)) {
                state->quiet_count = 0;
            }
            if (state->pause_timer <= 0 && event != 2 && event != 1) {
                state->pause_timer = (s32)((f32)rand_int(110, 170) * 60.0f);
            }
            if (state->health_pause_timer <= 0 && (event == 1 || event == 2)) {
                state->health_pause_timer = (s32)((f32)rand_int(110, 170) * 60.0f);
            }
        }
    }
}
