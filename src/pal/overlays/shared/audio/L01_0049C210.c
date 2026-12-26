#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct AnnouncerComment {
    s32 message_ids[2];
    f32 chance;
    u8 unlock_rule;
    u8 event;
    u8 padE[2];
    s32 repeat_delay_seconds;
    s32 record_id;
    s32 f18;
} AnnouncerComment;

typedef struct MessageRecord {
    u16 play_count;
    u8 pad2[2];
    u32 last_play_frame;
    u8 pad8[4];
} MessageRecord;

typedef struct DifficultyThreshold {
    f32 health_loss_tenths;
    u8 pad4[0x20];
} DifficultyThreshold;

typedef struct Moby {
    u8 pad0[0xBC];
    s16 class_id;
} Moby;

typedef struct Vehicle {
    u8 pad0[0x2B0];
    Moby *moby;
} Vehicle;

typedef struct PadButtons {
    u8 pad0[0x1A0];
    union {
        u64 all;
        s32 word[2];
    } buttons;
} PadButtons;

typedef struct Player {
    u8 pad0[0x2318];
    s32 weapon_id;
    u8 pad231C[0x26E4 - 0x231C];
    s32 inventory;
    u8 pad26E8[0x2E20 - 0x26E8];
    f32 health;
    u8 pad2E24[0x2EF4 - 0x2E24];
    Vehicle *vehicle;
    u8 pad2EF8[8];
    PadButtons *f2F00;
    u8 pad2F04[0x20];
    f32 max_health;
} Player;

typedef struct SquadInfo {
    u8 pad0[0x1D0];
    Moby *members[4];
} SquadInfo;

typedef struct AnnouncerState {
    s32 pause_timer;
    s32 current_line;
    s32 quiet_count;
    u8 fC;
    u8 low_health_announced;
    u8 squad_down_announced;
    u8 event8_announced;
    u8 event9_announced;
    u8 event6_announced;
    s16 event10_frames;
    s32 event11_frames;
    f32 last_health[2];
    s32 f20;
    s32 event8_frames;
    s32 event9_frames;
    s32 f2C;
    s32 health_pause_timer;
} AnnouncerState;

typedef struct AnnouncerMoby {
    u8 pad0[0xAC];
    AnnouncerState *state;
} AnnouncerMoby;

extern s32 message_request_pal(s16, s16, s16, s32, f32, f32, f32, f32);
extern s32 timer_tick_pal(s32 *);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern f32 *moby_get_damage_vars_pal(void *);
extern SquadInfo *squad_get_pal(void);
extern s32 weapon_get_omega_mod(s32, s32);
extern s32 tracked_moby_slot_is_free(s32);
extern MessageRecord message_records[];
extern u8 announcer_rule_one_blocker[];
extern u8 D_001F8E7C[];
extern u8 announcer_rule_seven_flags[];
extern u8 announcer_rule_five_flags[];
extern u8 announcer_rule_two_flags[];
extern u32 play_time_frames;
extern s32 game_difficulty;
extern s32 D_L01_0021EC5C;
extern Player *hero_pointers_pal[];
extern AnnouncerComment announcer_comment_lines[];
extern DifficultyThreshold D_L01_003BD58C[];

static __inline__ s32 flag(s32 flags, s32 bit) {
    return (flags >> bit) & 1;
}

/* Collects the comments whose event has happened and that have not been heard lately, plays one of them at random and sets the pauses until the next. */
void func_L01_0049C210__pal(AnnouncerMoby *announcer) {
    s32 candidates[84];
    AnnouncerState *state = announcer->state;
    s32 candidate_count = 0;
    s32 i;

    state->current_line = -1;
    timer_tick_pal(&state->pause_timer);
    timer_tick_pal(&state->health_pause_timer);
    for (i = 0; i < 81; i++) {
        u8 ok;
        u8 quiet;
        u8 quiet2;

        if (message_records[announcer_comment_lines[i].record_id].play_count != 0 &&
            play_time_frames - message_records[announcer_comment_lines[i].record_id].last_play_frame < (s32)((f32)announcer_comment_lines[i].repeat_delay_seconds * 50.0f)) {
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

            for (j = 0, player = hero_pointers_pal[0]; j < 10; player = hero_pointers_pal[++j]) {
                if (player != NULL &&
                    state->last_health[j] - player->health > player->max_health * (D_L01_003BD58C[game_difficulty].health_loss_tenths * 0.1f)) {
                    ok = quiet2;
                }
            }
            break;
        }
        case 3: {
            s32 j;
            Player *player;

            for (j = 0, player = hero_pointers_pal[0]; j < 10; player = hero_pointers_pal[++j]) {
                if (player != NULL && state->pause_timer <= 0 && player->health / player->max_health < 0.15f && player->health > 0.0f) {
                    ok = 1;
                }
            }
            if (ok) {
                if (state->low_health_announced) {
                    ok = 0;
                } else {
                    state->low_health_announced = 1;
                }
            } else if (state->low_health_announced) {
                state->low_health_announced = 0;
            }
            break;
        }
        case 5: {
            s32 any;
            s32 j;

            ok = 1;
            any = 0;
            for (j = 0; j < 4; j++) {
                Moby *moby = squad_get_pal()->members[j];

                if (moby != NULL) {
                    f32 *health = moby_get_damage_vars_pal(moby);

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
                if (state->squad_down_announced) {
                    ok = 0;
                } else {
                    state->squad_down_announced = 1;
                }
            } else if (state->squad_down_announced) {
                state->squad_down_announced = 0;
            }
            break;
        }
        case 6:
            ok = D_L01_0021EC5C == 1;
            if (ok) {
                if (state->event6_announced) {
                    ok = 0;
                } else {
                    state->event6_announced = 1;
                }
            } else if (state->event6_announced) {
                state->event6_announced = 0;
            }
            break;
        case 7: {
            s32 j;
            Player *player;

            for (j = 0, player = hero_pointers_pal[0]; j < 10; player = hero_pointers_pal[++j]) {
                if (player != NULL && state->quiet_count >= 26 && weapon_get_omega_mod(player->inventory, player->weapon_id) == 1) {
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

            for (j = 0, player = hero_pointers_pal[0]; j < 10; player = hero_pointers_pal[++j]) {
                if (player != NULL && player->vehicle != NULL && player->vehicle->moby != NULL && player->vehicle->moby->class_id == 0x2038) {
                    ok = 1;
                }
            }
            if (state->event8_announced == 0 && ok) {
                state->event8_frames++;
            } else {
                state->event8_frames = 0;
            }
            if (ok) {
                if (state->event8_announced || state->event8_frames < 500) {
                    ok = 0;
                } else {
                    state->event8_announced = 1;
                }
            } else if (state->event8_announced) {
                state->event8_announced = 0;
            }
            break;
        }
        case 9: {
            u8 was = state->event8_announced;
            s32 j;
            Player *player;

            for (j = 0, player = hero_pointers_pal[0]; j < 10; player = hero_pointers_pal[++j]) {
                if (player != NULL && player->vehicle != NULL && player->vehicle->moby != NULL && player->vehicle->moby->class_id == 0x2064) {
                    ok = 1;
                }
            }
            if (was == 0 && ok) {
                state->event9_frames++;
            } else {
                state->event9_frames = 0;
            }
            if (ok) {
                if (state->event9_announced == 0 && state->event9_frames >= 500) {
                    state->event9_announced = 1;
                } else {
                    ok = 0;
                }
            } else if (state->event9_announced) {
                state->event9_announced = 0;
            }
            break;
        }
        case 10: {
            s32 j;
            Player *player;

            for (j = 0, player = hero_pointers_pal[0]; j < 10; player = hero_pointers_pal[++j]) {
                if (player != NULL) {
                    if ((player->f2F00->buttons.word[1] & 0x80) && player->weapon_id == 1 && quiet) {
                        if (++state->event10_frames >= 10) {
                            ok = 1;
                        }
                    } else {
                        state->event10_frames--;
                    }
                }
            }
            break;
        }
        case 11: {
            s32 j;
            Player *player;

            for (j = 0, player = hero_pointers_pal[0]; j < 10; player = hero_pointers_pal[++j]) {
                if (player != NULL) {
                    if ((player->f2F00->buttons.all & 0x2800000000) && player->weapon_id == 2 && quiet) {
                        if (++state->event11_frames >= 200) {
                            ok = 1;
                        }
                    } else {
                        state->event11_frames = 0;
                    }
                }
            }
            break;
        }
        case 12: {
            s32 j;
            Player *player;

            ok = quiet;
            for (j = 0, player = hero_pointers_pal[0]; j < 10; player = hero_pointers_pal[++j]) {
                if (player != NULL && player->vehicle != NULL && player->vehicle->moby != NULL) {
                    ok = 0;
                }
            }
            break;
        }
        }

        switch (announcer_comment_lines[i].unlock_rule) {
        case 1:
            if (announcer_rule_one_blocker[0]) {
                ok = 0;
            }
            break;
        case 2:
            if (!flag(announcer_rule_two_flags[0], 2)) {
                ok = 0;
            }
            break;
        case 3:
            ok = (announcer_comment_lines[i].record_id == 0 || message_records[announcer_comment_lines[i].record_id].play_count == 0) ? ok : 0;
            break;
        case 4:
            ok = ((announcer_comment_lines[i].record_id == 0 || message_records[announcer_comment_lines[i].record_id].play_count == 0) && !flag(D_001F8E7C[0], 3)) ? ok : 0;
            break;
        case 5:
            ok = ((announcer_comment_lines[i].record_id == 0 || message_records[announcer_comment_lines[i].record_id].play_count == 0) && flag(announcer_rule_five_flags[0], 2)) ? ok : 0;
            break;
        case 6:
            if (announcer_comment_lines[i].f18) {
                ok = 0;
            }
            break;
        case 7:
            ok = ((announcer_comment_lines[i].record_id == 0 || message_records[announcer_comment_lines[i].record_id].play_count == 0) && flag(announcer_rule_seven_flags[0], 3)) ? ok : 0;
            break;
        }
        if (ok) {
            candidates[candidate_count++] = i;
        }
    }

    if (candidate_count > 0) {
        f32 roll = rand_range_pal(0.0f, (f32)candidate_count);
        s32 k = (s32)roll;
        s32 pick = candidates[k];

        if (!(roll - (f32)k > announcer_comment_lines[pick].chance)) {
            s32 event;
            s32 slot;

            state->current_line = pick;
            for (slot = 0; slot < 2; slot++) {
                if (announcer_comment_lines[state->current_line].message_ids[slot] != -1) {
                    message_request_pal(announcer_comment_lines[state->current_line].message_ids[slot], slot == 0 ? announcer_comment_lines[state->current_line].record_id : -1, 3, 0,
                                  0.0f, 1.0f, 0.0f, 64.0f);
                }
            }
            event = announcer_comment_lines[state->current_line].event;
            if (state->current_line != -1 && (event == 1 || event == 7 || event == 10 || event == 11)) {
                state->quiet_count = 0;
            }
            if (state->pause_timer <= 0 && event != 2 && event != 1) {
                state->pause_timer = (s32)((f32)rand_int_pal(110, 170) * 50.0f);
            }
            if (state->health_pause_timer <= 0 && (event == 1 || event == 2)) {
                state->health_pause_timer = (s32)((f32)rand_int_pal(110, 170) * 50.0f);
            }
        }
    }
}
