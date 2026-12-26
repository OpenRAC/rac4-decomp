/* L00 version, adapted from the matched NTSC-U resident subtitle update and
 * PAL src/pal/game/ui/hud/message_update.c. The U.S. rate is eight ticks per character. */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"
typedef struct Type001F1480 {
    u16 count;
    u8 pad2[2];
    u32 last_time;
    u32 level_mask;
} Type001F1480;

extern Type001F1480 message_records[];
extern u8 *hero_by_player[];
enum { PLAYER_SLOT_COUNT = 10 };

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

extern State message_playback_state_l00[];
extern Queue subtitle_event_queue;
extern Options game_settings;
extern s32 game_state, current_level;
extern u32 play_time_frames;

extern Message *message_table;
extern Slot D_004C8A98[];

extern s32 func_L00_005BC9B8(s16 *);
extern void func_L00_005CA110(void);
extern void func_L00_005CA0F8(s32);
extern u32 func_L00_005CA660(void);
extern s32 func_L00_005CA278(s32);
extern void func_L00_005CA628(void);
extern s32 func_L00_005C9F38(s32);
extern s32 func_L00_005CA168(s32);
extern void func_L00_00600AB0(s32, s32, s32, s32 *, s32 *, s32);
extern u32 func_L00_005FFF10(s32, s32, s32, void *, u32);
extern s32 func_L00_006001B0(f32, f32, void *, u32);
extern s32 func_L00_00600220(s32, s32, f32, f32);
extern s32 libc_strlen(char *);
extern s32 func_L00_005CA698(void);
extern s32 func_L00_005F0FC0(s32, s32, s32);
extern s32 func_L00_005C9FE8(void);
extern s32 func_L00_005CA078(void);
extern void func_L00_005C9D50(void);
extern void func_L00_005C9DF8(void);

static inline void updateRecord(s32 record) {
    Type001F1480 *base = message_records;
    Type001F1480 *rec = base + record;
    u32 current;

    if (rec->count <= 0xFFFE) rec->count++;
    current = play_time_frames;
    if (rec->last_time < current) rec->last_time = current;
    rec->level_mask = rec->level_mask | (1 << ((current_level - 1) % 20)) | 0x80000000;
}


extern s32 is_multiplayer, is_offline_arena_level;
extern u8 *hero_by_player[];
extern s32 level_speech_stream;

/* Advances the queued local message: waits for the start timer, picks the next event and its
   subtitle line for the current options, plays its sound, sets how long it shows and ends it
   after its delay. */
void subtitle_update_mp(void)
{
    if (!message_playback_state_l00[0].active) {
        if (func_L00_005BC9B8(&message_playback_state_l00[0].wait)) {
            message_playback_state_l00[0].active = 1;
        }
        return;
    }
    if (game_state != 0 && game_state != 4) return;
    if (!game_settings.sound) func_L00_005CA110();
    message_playback_state_l00[0].age++;
    switch (message_playback_state_l00[0].mode) {
    case 0:
        if (message_playback_state_l00[0].pending) {
            func_L00_005CA0F8(2);
            return;
        }
        while (!func_L00_005CA698()) {
            s32 index = func_L00_005CA660();
            if (subtitle_event_queue.events[index].id == -1 || (message_playback_state_l00[0].index = func_L00_005CA278(subtitle_event_queue.events[index].id)) == -1) {
                func_L00_005CA628();
                continue;
            }

            message_playback_state_l00[0].id = subtitle_event_queue.events[index].id;
            message_playback_state_l00[0].record = subtitle_event_queue.events[index].record;
            message_playback_state_l00[0].line = -1;
            if (!game_settings.layout && message_table[message_playback_state_l00[0].index].single != -1) {
                message_playback_state_l00[0].line = func_L00_005CA278(message_table[message_playback_state_l00[0].index].single);
                if (func_L00_005C9F38(subtitle_event_queue.events[index].id)) {
                    func_L00_005CA168(subtitle_event_queue.events[index].id);
                } else if (message_playback_state_l00[0].line != -1) {
                    func_L00_005CA168(message_table[message_playback_state_l00[0].index].single);
                }
            }
            if (message_playback_state_l00[0].line == -1 && is_multiplayer == 0 && is_offline_arena_level == 1 && message_table[message_playback_state_l00[0].index].special != -1) {
                message_playback_state_l00[0].line = func_L00_005CA278(message_table[message_playback_state_l00[0].index].special);
                if (func_L00_005C9F38(subtitle_event_queue.events[index].id)) {
                    func_L00_005CA168(subtitle_event_queue.events[index].id);
                } else if (message_playback_state_l00[0].line != -1) {
                    func_L00_005CA168(message_table[message_playback_state_l00[0].index].special);
                }
            }
            if (message_playback_state_l00[0].line == -1 && message_table[message_playback_state_l00[0].index].normal != -1) {
                message_playback_state_l00[0].line = func_L00_005CA278(message_table[message_playback_state_l00[0].index].normal);
                if (func_L00_005C9F38(subtitle_event_queue.events[index].id)) {
                    func_L00_005CA168(subtitle_event_queue.events[index].id);
                } else if (message_playback_state_l00[0].line != -1) {
                    func_L00_005CA168(message_table[message_playback_state_l00[0].index].normal);
                }
            }
            if (message_playback_state_l00[0].line != -1) {
                s32 i;
                u8 *player;
                for (i = 0, player = hero_by_player[0]; i < PLAYER_SLOT_COUNT; player = hero_by_player[++i]) {
                    if (player) {
                        s32 kind = D_004C8A98[*(s32 *)(player + 0x2F10)].kind;
                        if (kind && kind != 17) break;
                    }
                }
            }
            func_L00_005CA110();
            if (game_settings.sound) {
                u16 sound = message_table[message_playback_state_l00[0].index].sound;
                if ((s16)sound != -1 &&
                    (message_table[message_playback_state_l00[0].index].id != 0x3337 || game_settings.layout)) {
                    s32 id = sound & 0x7FFF;
                    u32 flag = ((u32)sound << 16) >> 31;
                    void *source = subtitle_event_queue.events[index].source;
                    s32 available, size;

                    func_L00_00600AB0((s32)&level_speech_stream, id, 2, &available, &size, 0);
                    if (available) {
                        message_playback_state_l00[0].handle = func_L00_005FFF10((s32)&level_speech_stream, id, 2, source, flag);
                        if (message_playback_state_l00[0].handle != 0xFFFFFFFFu && source) {
                            func_L00_006001B0(subtitle_event_queue.events[index].x, subtitle_event_queue.events[index].y, &level_speech_stream, message_playback_state_l00[0].handle);
                            func_L00_00600220((s32)&level_speech_stream, message_playback_state_l00[0].handle, subtitle_event_queue.events[index].nearDist, subtitle_event_queue.events[index].farDist);
                        }
                    }
                }
            }
            if (message_playback_state_l00[0].record >= 0) {
                updateRecord(message_playback_state_l00[0].record);
            }
            func_L00_005CA628();
            if ((game_settings.text && message_playback_state_l00[0].line != -1) || message_playback_state_l00[0].handle != 0xFFFFFFFFu) {
                if (message_playback_state_l00[0].line != -1) {
                    u32 length = libc_strlen(message_table[message_playback_state_l00[0].line].text);
                    message_playback_state_l00[0].duration = length << 3;
                }
                func_L00_005CA0F8(1);
                return;
            }
        }
        break;
    case 1:
        if (message_playback_state_l00[0].line != -1) func_L00_005F0FC0(0, 17, 0);
        if (func_L00_005C9FE8() || func_L00_005CA078()) func_L00_005C9D50();
        break;
    case 2:
        if (!message_playback_state_l00[0].pending || func_L00_005BC9B8(&message_playback_state_l00[0].delay)) {
            func_L00_005CA0F8(0);
            func_L00_005C9DF8();
        }
        break;
    }
}

