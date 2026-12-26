#include "common.h"
#include "pal/message_queue.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

extern s32 is_online_game, D_0021EE58;
extern u8 *hero_list[];
extern s32 D_002215D0;

/* Per-frame update of the queued messages: takes the next one, picks its variant, starts its
   voice and subtitle, and ends it when its sound or timer is done. */
void message_update(void)
{
    if (!message_state[0].active) {
        if (timer_tick_short(&message_state[0].wait)) {
            message_state[0].active = 1;
        }
        return;
    }
    if (game_state != 0 && game_state != 4) return;
    if (!game_settings.sound) message_stop_voice();
    message_state[0].age++;
    switch (message_state[0].mode) {
    case 0:
        if (message_state[0].pending) {
            func_0045E1E0(2);
            return;
        }
        while (!message_queue_is_empty()) {
            s32 index = message_queue_next_index();
            if (message_queue.events[index].id == -1 || (message_state[0].index = message_index_find(message_queue.events[index].id)) == -1) {
                message_queue_pop();
                continue;
            }

            message_state[0].id = message_queue.events[index].id;
            message_state[0].record = message_queue.events[index].record;
            message_state[0].line = -1;
            if (!game_settings.layout && message_table[message_state[0].index].single != -1) {
                message_state[0].line = message_index_find(message_table[message_state[0].index].single);
                if (func_0045E020(message_queue.events[index].id)) {
                    help_log_add(message_queue.events[index].id);
                } else if (message_state[0].line != -1) {
                    help_log_add(message_table[message_state[0].index].single);
                }
            }
            if (message_state[0].line == -1 && is_online_game == 0 && D_0021EE58 == 1 && message_table[message_state[0].index].special != -1) {
                message_state[0].line = message_index_find(message_table[message_state[0].index].special);
                if (func_0045E020(message_queue.events[index].id)) {
                    help_log_add(message_queue.events[index].id);
                } else if (message_state[0].line != -1) {
                    help_log_add(message_table[message_state[0].index].special);
                }
            }
            if (message_state[0].line == -1 && message_table[message_state[0].index].normal != -1) {
                message_state[0].line = message_index_find(message_table[message_state[0].index].normal);
                if (func_0045E020(message_queue.events[index].id)) {
                    help_log_add(message_queue.events[index].id);
                } else if (message_state[0].line != -1) {
                    help_log_add(message_table[message_state[0].index].normal);
                }
            }
            if (message_state[0].line != -1) {
                s32 i;
                u8 *player;
                for (i = 0, player = hero_list[0]; i < PAL_PLAYER_SLOT_COUNT; player = hero_list[++i]) {
                    if (player) {
                        s32 kind = prompt_slots[*(s32 *)(player + 0x2F10)].kind;
                        if (kind && kind != 17) break;
                    }
                }
            }
            message_stop_voice();
            if (game_settings.sound) {
                u16 sound = message_table[message_state[0].index].sound;
                if ((s16)sound != -1 &&
                    (message_table[message_state[0].index].id != 0x3337 || game_settings.layout)) {
                    s32 id = sound & 0x7FFF;
                    u32 flag = ((u32)sound << 16) >> 31;
                    void *source = message_queue.events[index].source;
                    s32 available, size;

                    sound_stream_find_sectors((s32)&D_002215D0, id, 2, &available, &size, 0);
                    if (available) {
                        message_state[0].handle = voice_stream_play((s32)&D_002215D0, id, 2, source, flag);
                        if (message_state[0].handle != 0xFFFFFFFFu && source) {
                            sound_stream_set_xy(message_queue.events[index].x, message_queue.events[index].y, &D_002215D0, message_state[0].handle);
                            sound_stream_set_distance_range((s32)&D_002215D0, message_state[0].handle, message_queue.events[index].nearDist, message_queue.events[index].farDist);
                        }
                    }
                }
            }
            if (message_state[0].record >= 0) {
                updateRecord(message_state[0].record);
            }
            message_queue_pop();
            if ((game_settings.text && message_state[0].line != -1) || message_state[0].handle != 0xFFFFFFFFu) {
                if (message_state[0].line != -1) {
                    u32 length = libc_strlen(message_table[message_state[0].line].text);
                    u32 frames = length << 5;
                    length <<= 3;
                    frames += length;
                    message_state[0].duration = (frames + 2) / 6;
                }
                func_0045E1E0(1);
                return;
            }
        }
        break;
    case 1:
        if (message_state[0].line != -1) prompt_claim(0, 17, 0);
        if (message_skip_is_requested() || message_playback_is_finished()) message_cancel_current();
        break;
    case 2:
        if (!message_state[0].pending || timer_tick_short(&message_state[0].delay)) {
            func_0045E1E0(0);
            message_clear_pending();
        }
        break;
    }
}
