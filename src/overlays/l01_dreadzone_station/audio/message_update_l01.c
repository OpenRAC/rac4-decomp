#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    s32 mode, age, id, index, line, record, field18;
    u32 handle;
    s16 wait, duration, delay;
    u8 active, pending;
} State;

typedef struct {
    s32 id : 16;
    s32 record : 14;
    s32 rank : 2;
    void *source;
    f32 x, y, nearDist, farDist;
} Event;

typedef struct {
    s16 tail, head, count, pad;
    Event events[16];
} Queue;

typedef struct {
    char *text;
    s16 id, normal, single, special;
    u16 sound, pad;
} Message;

typedef struct {
    u8 pad0[4];
    u8 sound, text;
    u8 pad6[0xA2];
    u8 layout;
} Options;

typedef struct {
    s32 kind;
    u8 pad[0x18];
} Slot;

typedef struct {
    u16 show_count;
    u8 pad2[2];
    u32 last_shown_time;
    u32 shown_levels_mask;
} HelpMessageRecord;

extern State message_playback_state[];
extern Queue D_0024AD48;
extern Options game_settings;
extern s32 game_state, current_level;
extern u32 play_time_frames;
extern s32 multiplayer_match_mode, coop_campaign_active;
extern Message *D_00222C24;
extern s32 message_voice_stream;
extern u8 *hero_pointers[];
extern Slot player_prompt_slots[];
extern HelpMessageRecord message_records[];

extern s32 timer_tick_short(s16 *);
extern void message_stop_voice(void);
extern void message_set_mode(s32);
extern u32 message_queue_next_index(void);
extern s32 message_index_find(s32);
extern void message_queue_pop(void);
extern s32 func_0045E020(s32);
extern s32 help_log_add(s32);
extern void sound_stream_find_sectors(s32, s32, s32, s32 *, s32 *, s32);
extern u32 voice_stream_play(s32, s32, s32, void *, u32);
extern s32 sound_stream_set_xy(f32, f32, void *, u32);
extern s32 sound_stream_set_distance_range(s32, s32, f32, f32);
extern s32 libc_strlen(char *);
extern s32 message_queue_is_empty(void);
extern s32 prompt_claim(s32, s32, s32);
extern s32 message_skip_is_requested(void);
extern s32 message_playback_is_finished(void);
extern void message_cancel_current(void);
extern void message_clear_pending(void);

static inline void updateRecord(s32 record) {
    HelpMessageRecord *base = message_records;
    HelpMessageRecord *rec = base + record;
    u32 current;

    if (rec->show_count <= 0xFFFE) rec->show_count++;
    current = play_time_frames;
    if (rec->last_shown_time < current) rec->last_shown_time = current;
    rec->shown_levels_mask = rec->shown_levels_mask | (1 << ((current_level - 1) % 20)) | 0x80000000;
}

/* Per-frame update of the queued messages: takes the next one, picks its variant, starts its
   voice and subtitle, and ends it when its sound is over. */
void message_update_l01(void) {
    if (!message_playback_state[0].active) {
        if (timer_tick_short(&message_playback_state[0].wait)) {
            message_playback_state[0].active = 1;
        }
        return;
    }
    if (game_state != 0 && game_state != 4) return;
    if (!game_settings.sound) message_stop_voice();
    message_playback_state[0].age++;
    switch (message_playback_state[0].mode) {
    case 0:
        if (message_playback_state[0].pending) {
            message_set_mode(2);
            return;
        }
        while (!message_queue_is_empty()) {
            s32 index = message_queue_next_index();
            if (D_0024AD48.events[index].id == -1 || (message_playback_state[0].index = message_index_find(D_0024AD48.events[index].id)) == -1) {
                message_queue_pop();
                continue;
            }

            message_playback_state[0].id = D_0024AD48.events[index].id;
            message_playback_state[0].record = D_0024AD48.events[index].record;
            message_playback_state[0].line = -1;
            if (!game_settings.layout && D_00222C24[message_playback_state[0].index].single != -1) {
                message_playback_state[0].line = message_index_find(D_00222C24[message_playback_state[0].index].single);
                if (func_0045E020(D_0024AD48.events[index].id)) {
                    help_log_add(D_0024AD48.events[index].id);
                } else if (message_playback_state[0].line != -1) {
                    help_log_add(D_00222C24[message_playback_state[0].index].single);
                }
            }
            if (message_playback_state[0].line == -1 && multiplayer_match_mode == 0 && coop_campaign_active == 1 && D_00222C24[message_playback_state[0].index].special != -1) {
                message_playback_state[0].line = message_index_find(D_00222C24[message_playback_state[0].index].special);
                if (func_0045E020(D_0024AD48.events[index].id)) {
                    help_log_add(D_0024AD48.events[index].id);
                } else if (message_playback_state[0].line != -1) {
                    help_log_add(D_00222C24[message_playback_state[0].index].special);
                }
            }
            if (message_playback_state[0].line == -1 && D_00222C24[message_playback_state[0].index].normal != -1) {
                message_playback_state[0].line = message_index_find(D_00222C24[message_playback_state[0].index].normal);
                if (func_0045E020(D_0024AD48.events[index].id)) {
                    help_log_add(D_0024AD48.events[index].id);
                } else if (message_playback_state[0].line != -1) {
                    help_log_add(D_00222C24[message_playback_state[0].index].normal);
                }
            }
            if (message_playback_state[0].line != -1) {
                s32 i;
                u8 *player;
                for (i = 0, player = hero_pointers[0]; i < 10; player = hero_pointers[++i]) {
                    if (player) {
                        s32 kind = player_prompt_slots[*(s32 *)(player + 0x2F10)].kind;
                        if (kind && kind != 17) break;
                    }
                }
            }
            message_stop_voice();
            if (game_settings.sound) {
                u16 sound = D_00222C24[message_playback_state[0].index].sound;
                if ((s16)sound != -1 &&
                    (D_00222C24[message_playback_state[0].index].id != 0x3337 || game_settings.layout)) {
                    s32 id = sound & 0x7FFF;
                    u32 flag = ((u32)sound << 16) >> 31;
                    void *source = D_0024AD48.events[index].source;
                    s32 available, size;

                    sound_stream_find_sectors((s32)&message_voice_stream, id, 2, &available, &size, 0);
                    if (available) {
                        message_playback_state[0].handle = voice_stream_play((s32)&message_voice_stream, id, 2, source, flag);
                        if (message_playback_state[0].handle != 0xFFFFFFFFu && source) {
                            sound_stream_set_xy(D_0024AD48.events[index].x, D_0024AD48.events[index].y, &message_voice_stream, message_playback_state[0].handle);
                            sound_stream_set_distance_range((s32)&message_voice_stream, message_playback_state[0].handle, D_0024AD48.events[index].nearDist, D_0024AD48.events[index].farDist);
                        }
                    }
                }
            }
            if (message_playback_state[0].record >= 0) {
                updateRecord(message_playback_state[0].record);
            }
            message_queue_pop();
            if ((game_settings.text && message_playback_state[0].line != -1) || message_playback_state[0].handle != 0xFFFFFFFFu) {
                if (message_playback_state[0].line != -1) {
                    message_playback_state[0].duration = libc_strlen(D_00222C24[message_playback_state[0].line].text) << 3;
                }
                message_set_mode(1);
                return;
            }
        }
        break;
    case 1:
        if (message_playback_state[0].line != -1) prompt_claim(0, 17, 0);
        if (message_skip_is_requested() || message_playback_is_finished()) message_cancel_current();
        break;
    case 2:
        if (!message_playback_state[0].pending || timer_tick_short(&message_playback_state[0].delay)) {
            message_set_mode(0);
            message_clear_pending();
        }
        break;
    }
}
