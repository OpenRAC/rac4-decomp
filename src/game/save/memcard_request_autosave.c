/* cflags: */
/* C from the PAL source src/pal/game/save/memcard_request_autosave.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct B8 {
    u8 b[8];
} B8;

typedef struct Ent {
    s32 level;
    s32 bolts;
    s32 challenge_mode;
    s32 play_time;
    B8 x44;
    s32 difficulty;
    u8 pad50[4];
} Ent;

typedef struct Card {
    u8 pad0[0x18];
    s16 save_slot;
    u8 pad1A[0x1A];
    Ent e[8];
} Card;

extern u8 memcard_state[];
extern s32 memcard_save_clock;
extern s32 player_progress[];
extern s32 current_level;
extern s32 save_play_time_frames;
extern s32 memcard_summary_difficulty;
extern u8 save_common_section_buffer[];
extern u8 save_repeated_section_buffer[];
extern u8 save_common_sections[];
extern u8 save_repeated_sections[];
extern s32 cd_read_clock(void *);
extern void scf_convert_to_local_time(void *);
extern s32 memcard_request(s32 mode, s32 a, s32 b, s32 c);
extern s32 game_challenge_mode_value(void);
extern s32 save_section_pack(void *, s32, void *);

static inline void settag(u8 *t, s32 i) {
    *(B8 *)(t + i * 32) = *(B8 *)&memcard_save_clock;
}

static inline u8 *card(void) {
    return memcard_state;
}

/* Requests a save to the selected card: packs the common sections and this level's repeated
   sections and queues operation 0xF. Returns whether that operation is queued, or whether force
   is 0 when no card can be saved to. */
s32 memcard_request_autosave(s32 force) {
    u8 *memcard;
    s32 level;

    cd_read_clock(&memcard_save_clock);
    scf_convert_to_local_time(&memcard_save_clock);
    memcard = card();
    if (*(s32 *)(memcard + 0x1B0) == -1 || *(s16 *)(memcard + *(s32 *)(memcard + 0x1B0) * 0xD4 + 0x18) < 0) {
        return force == 0;
    }
    *(s32 *)(memcard + 0x1E4) |= force;
    if (*(s32 *)(memcard + 0x1E4) != 0) {
        if (force == 0) {
            memcard_request(7, 0, 0, 0);
        }
        if (*(s32 *)(memcard + 0x1E4) != 0 && *(s32 *)(memcard + 0x1C4) < 3 && *(s32 *)(memcard + 0x1CC) < 0) {
            level = current_level;
            *(s32 *)(memcard + 0x1B8) = (level - 1) % 20;
            ((Card *)memcard)->e[((Card *)memcard)->save_slot].bolts = player_progress[0];
            ((Card *)memcard)->e[((Card *)memcard)->save_slot].level = level;
            ((Card *)memcard)->e[((Card *)memcard)->save_slot].play_time = save_play_time_frames;
            settag(memcard + 0x44, *(s16 *)(memcard + 0x18));
            ((Card *)memcard)->e[((Card *)memcard)->save_slot].challenge_mode = game_challenge_mode_value();
            ((Card *)memcard)->e[((Card *)memcard)->save_slot].difficulty = memcard_summary_difficulty;
            save_section_pack(save_common_section_buffer, 0, save_common_sections);
            save_section_pack(save_repeated_section_buffer, *(s32 *)(memcard + 0x1B8), save_repeated_sections);
            if (*(s32 *)(memcard + 0x1CC) < 0) {
                *(s32 *)(memcard + 0x1CC) = 0xF;
                *(s32 *)(memcard + 0x1D0) = *(s32 *)(memcard + 0x1B0);
            }
        }
    }
    return *(s32 *)(card() + 0x1CC) == 0xF;
}
