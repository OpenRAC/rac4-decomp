#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    char c[8];
} Name;

typedef struct {
    s32 time;
    s32 score;
    s32 level;
    s32 count;
    Name name;
    s32 kind;
    s32 pad1C;
} SlotInfo;

typedef struct {
    u8 pad00[0x34];
    SlotInfo slots[13];
    u8 pad1D4[0x10];
    s32 ready;
} Card;

typedef struct {
    s32 score;
    u8 pad04[0x22];
    u8 level;
} Progress;

extern Card memcard_state;
extern Progress player_progress;
extern s32 save_dialog[];
extern s32 current_level[1];
extern s32 save_play_time_frames[1];
extern s32 memcard_summary_difficulty[1];
extern Name memcard_save_clock;

extern s32 memcard_screen_get_state(void);

/* Copies a name. */
static __inline__ void copy_name(Name *to, const Name *from) { *to = *from; }

/* When the save is confirmed, fills the selected slot's summary. */
s32 save_dialog_fill_slot_summary(void)
{
    s32 answer = memcard_screen_get_state();

    if (answer == 1) {
        s32 index = save_dialog[1];
        memcard_state.ready = answer;
        memcard_state.slots[index].score = player_progress.score;
        memcard_state.slots[index].time = current_level[0];
        memcard_state.slots[index].count = save_play_time_frames[0];
        copy_name(&memcard_state.slots[index].name, &memcard_save_clock);
        memcard_state.slots[index].level = player_progress.level;
        memcard_state.slots[index].kind = memcard_summary_difficulty[0];
    }
    return 0;
}
