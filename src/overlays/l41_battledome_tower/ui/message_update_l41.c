/* Adapted from the PAL subtitle update in merged src/pal/game/ui/hud/message_update.c.
 * Regional NTSC-U uses eight duration ticks per character rather than the PAL rate. */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"
#include "names/resident_data.h"
typedef struct MessageRecord {
    u16 play_count;
    u8 pad2[2];
    u32 f4;
    u32 level_mask;
} MessageRecord;

extern MessageRecord message_records[];
extern u8 *hero_list_full[];
enum { PLAYER_SLOT_COUNT = 10 };

typedef struct {
    s32 mode, age, id, index, line, record, field18;
    u32 handle;
    s16 wait, duration, delay;
    u8 active, pending;
} MessageState;

typedef struct {
    s32 id : 16;
    s32 record : 14;
    s32 rank : 2;
    void *source;
    f32 x, y, nearDist, farDist;
} MessageRequest;

typedef struct {
    s16 tail, head, count, pad;
    MessageRequest events[16];
} MessageQueue;

typedef struct {
    char *text;
    s16 id, normal, single, special;
    u16 sound, pad;
} MessageDef;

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

extern MessageState message_playback_state_l41[];
extern MessageQueue message_request_queue_l41;
extern Options game_settings;
extern s32 game_state, current_level;
extern u32 play_time_frames;

extern MessageDef *message_table_l41;
extern Slot player_prompt_slots[];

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
    MessageRecord *base = message_records;
    MessageRecord *rec = base + record;
    u32 current;

    if (rec->play_count <= 0xFFFE) rec->play_count++;
    current = play_time_frames;
    if (rec->f4 < current) rec->f4 = current;
    rec->level_mask = rec->level_mask | (1 << ((current_level - 1) % 20)) | 0x80000000;
}

extern s32 is_multiplayer, local_play_mode_l41;
extern u8 *hero_list_full[];
extern s32 message_voice_stream_l41;

/* Process the next frontend message and its sound and subtitle timers. */
void message_update_l41(void)
{
    if (!message_playback_state_l41[0].active) {
        if (timer_tick_short(&message_playback_state_l41[0].wait)) {
            message_playback_state_l41[0].active = 1;
        }
        return;
    }
    if (game_state != 0 && game_state != 4) return;
    if (!game_settings.sound) message_stop_voice();
    message_playback_state_l41[0].age++;
    switch (message_playback_state_l41[0].mode) {
    case 0:
        if (message_playback_state_l41[0].pending) {
            message_set_mode(2);
            return;
        }
        while (!message_queue_is_empty()) {
            s32 index = message_queue_next_index();
            if (message_request_queue_l41.events[index].id == -1 || (message_playback_state_l41[0].index = message_index_find(message_request_queue_l41.events[index].id)) == -1) {
                message_queue_pop();
                continue;
            }

            message_playback_state_l41[0].id = message_request_queue_l41.events[index].id;
            message_playback_state_l41[0].record = message_request_queue_l41.events[index].record;
            message_playback_state_l41[0].line = -1;
            if (!game_settings.layout && message_table_l41[message_playback_state_l41[0].index].single != -1) {
                message_playback_state_l41[0].line = message_index_find(message_table_l41[message_playback_state_l41[0].index].single);
                if (func_0045E020(message_request_queue_l41.events[index].id)) {
                    help_log_add(message_request_queue_l41.events[index].id);
                } else if (message_playback_state_l41[0].line != -1) {
                    help_log_add(message_table_l41[message_playback_state_l41[0].index].single);
                }
            }
            if (message_playback_state_l41[0].line == -1 && is_multiplayer == 0 && local_play_mode_l41 == 1 && message_table_l41[message_playback_state_l41[0].index].special != -1) {
                message_playback_state_l41[0].line = message_index_find(message_table_l41[message_playback_state_l41[0].index].special);
                if (func_0045E020(message_request_queue_l41.events[index].id)) {
                    help_log_add(message_request_queue_l41.events[index].id);
                } else if (message_playback_state_l41[0].line != -1) {
                    help_log_add(message_table_l41[message_playback_state_l41[0].index].special);
                }
            }
            if (message_playback_state_l41[0].line == -1 && message_table_l41[message_playback_state_l41[0].index].normal != -1) {
                message_playback_state_l41[0].line = message_index_find(message_table_l41[message_playback_state_l41[0].index].normal);
                if (func_0045E020(message_request_queue_l41.events[index].id)) {
                    help_log_add(message_request_queue_l41.events[index].id);
                } else if (message_playback_state_l41[0].line != -1) {
                    help_log_add(message_table_l41[message_playback_state_l41[0].index].normal);
                }
            }
            if (message_playback_state_l41[0].line != -1) {
                s32 i;
                u8 *player;
                for (i = 0, player = hero_list_full[0]; i < PLAYER_SLOT_COUNT; player = hero_list_full[++i]) {
                    if (player) {
                        s32 kind = player_prompt_slots[*(s32 *)(player + 0x2F10)].kind;
                        if (kind && kind != 17) break;
                    }
                }
            }
            message_stop_voice();
            if (game_settings.sound) {
                u16 sound = message_table_l41[message_playback_state_l41[0].index].sound;
                if ((s16)sound != -1 &&
                    (message_table_l41[message_playback_state_l41[0].index].id != 0x3337 || game_settings.layout)) {
                    s32 id = sound & 0x7FFF;
                    u32 flag = ((u32)sound << 16) >> 31;
                    void *source = message_request_queue_l41.events[index].source;
                    s32 available, size;

                    sound_stream_find_sectors((s32)&message_voice_stream_l41, id, 2, &available, &size, 0);
                    if (available) {
                        message_playback_state_l41[0].handle = voice_stream_play((s32)&message_voice_stream_l41, id, 2, source, flag);
                        if (message_playback_state_l41[0].handle != 0xFFFFFFFFu && source) {
                            sound_stream_set_xy(message_request_queue_l41.events[index].x, message_request_queue_l41.events[index].y, &message_voice_stream_l41, message_playback_state_l41[0].handle);
                            sound_stream_set_distance_range((s32)&message_voice_stream_l41, message_playback_state_l41[0].handle, message_request_queue_l41.events[index].nearDist, message_request_queue_l41.events[index].farDist);
                        }
                    }
                }
            }
            if (message_playback_state_l41[0].record >= 0) {
                updateRecord(message_playback_state_l41[0].record);
            }
            message_queue_pop();
            if ((game_settings.text && message_playback_state_l41[0].line != -1) || message_playback_state_l41[0].handle != 0xFFFFFFFFu) {
                if (message_playback_state_l41[0].line != -1) {
                    u32 length = libc_strlen(message_table_l41[message_playback_state_l41[0].line].text);
                    message_playback_state_l41[0].duration = length << 3;
                }
                message_set_mode(1);
                return;
            }
        }
        break;
    case 1:
        if (message_playback_state_l41[0].line != -1) prompt_claim(0, 17, 0);
        if (message_skip_is_requested() || message_playback_is_finished()) message_cancel_current();
        break;
    case 2:
        if (!message_playback_state_l41[0].pending || timer_tick_short(&message_playback_state_l41[0].delay)) {
            message_set_mode(0);
            message_clear_pending();
        }
        break;
    }
}
