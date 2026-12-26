/* Adapted from independently verified project NTSC-U resident subtitle updater 0045D168; this proof is frontbin only. */
/* Adapted from the PAL subtitle update in merged src/pal/game/ui/hud/message_update.c.
 * NTSC-U uses eight duration ticks per character rather than the PAL rate. */
#include "common.h"
#include "names/core.h"
#include "names/frontbin.h"
#include "names/resident_data.h"
typedef struct HelpMessageRecord {
    u16 show_count;
    u8 pad2[2];
    u32 last_shown_time;
    u32 shown_levels_mask;
} HelpMessageRecord;

extern HelpMessageRecord message_records[];
extern u8 *frontend_hero_list[];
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

extern State help_message_state[];
extern Queue help_message_queue;
extern Options game_settings;
extern s32 game_state, current_level;
extern u32 play_time_frames;

extern Message *help_message_table;
extern Slot D_003D7B48[];

extern s32 func_FB_00452B88(s16 *);
extern void func_FB_0045D878(void);
extern void func_FB_0045D860(s32);
extern u32 func_FB_0045DDC8(void);
extern s32 func_FB_0045D9E0(s32);
extern void func_FB_0045DD90(void);
extern s32 func_FB_0045D6A0(s32);
extern s32 func_FB_0045D8D0(s32);
extern void func_FB_004899B0(s32, s32, s32, s32 *, s32 *, s32);
extern u32 func_FB_00488E10(s32, s32, s32, void *, u32);
extern s32 func_FB_004890B0(f32, f32, void *, u32);
extern s32 func_FB_00489120(s32, s32, f32, f32);
extern s32 libc_strlen(char *);
extern s32 func_FB_0045DE00(void);
extern s32 func_FB_0047A5B8(s32, s32, s32);
extern s32 func_FB_0045D750(void);
extern s32 func_FB_0045D7E0(void);
extern void func_FB_0045D4B8(void);
extern void func_FB_0045D560(void);

static inline void updateRecord(s32 record) {
    HelpMessageRecord *base = message_records;
    HelpMessageRecord *rec = base + record;
    u32 current;

    if (rec->show_count <= 0xFFFE) rec->show_count++;
    current = play_time_frames;
    if (rec->last_shown_time < current) rec->last_shown_time = current;
    rec->shown_levels_mask = rec->shown_levels_mask | (1 << ((current_level - 1) % 20)) | 0x80000000;
}


extern s32 frontend_pending_game_state, local_play_mode;
extern u8 *frontend_hero_list[];
extern s32 voice_stream_player;

/* Process the next frontend message and its sound and subtitle timers. */
void help_message_update(void)
{
    if (!help_message_state[0].active) {
        if (func_FB_00452B88(&help_message_state[0].wait)) {
            help_message_state[0].active = 1;
        }
        return;
    }
    if (game_state != 0 && game_state != 4) return;
    if (!game_settings.sound) func_FB_0045D878();
    help_message_state[0].age++;
    switch (help_message_state[0].mode) {
    case 0:
        if (help_message_state[0].pending) {
            func_FB_0045D860(2);
            return;
        }
        while (!func_FB_0045DE00()) {
            s32 index = func_FB_0045DDC8();
            if (help_message_queue.events[index].id == -1 || (help_message_state[0].index = func_FB_0045D9E0(help_message_queue.events[index].id)) == -1) {
                func_FB_0045DD90();
                continue;
            }

            help_message_state[0].id = help_message_queue.events[index].id;
            help_message_state[0].record = help_message_queue.events[index].record;
            help_message_state[0].line = -1;
            if (!game_settings.layout && help_message_table[help_message_state[0].index].single != -1) {
                help_message_state[0].line = func_FB_0045D9E0(help_message_table[help_message_state[0].index].single);
                if (func_FB_0045D6A0(help_message_queue.events[index].id)) {
                    func_FB_0045D8D0(help_message_queue.events[index].id);
                } else if (help_message_state[0].line != -1) {
                    func_FB_0045D8D0(help_message_table[help_message_state[0].index].single);
                }
            }
            if (help_message_state[0].line == -1 && frontend_pending_game_state == 0 && local_play_mode == 1 && help_message_table[help_message_state[0].index].special != -1) {
                help_message_state[0].line = func_FB_0045D9E0(help_message_table[help_message_state[0].index].special);
                if (func_FB_0045D6A0(help_message_queue.events[index].id)) {
                    func_FB_0045D8D0(help_message_queue.events[index].id);
                } else if (help_message_state[0].line != -1) {
                    func_FB_0045D8D0(help_message_table[help_message_state[0].index].special);
                }
            }
            if (help_message_state[0].line == -1 && help_message_table[help_message_state[0].index].normal != -1) {
                help_message_state[0].line = func_FB_0045D9E0(help_message_table[help_message_state[0].index].normal);
                if (func_FB_0045D6A0(help_message_queue.events[index].id)) {
                    func_FB_0045D8D0(help_message_queue.events[index].id);
                } else if (help_message_state[0].line != -1) {
                    func_FB_0045D8D0(help_message_table[help_message_state[0].index].normal);
                }
            }
            if (help_message_state[0].line != -1) {
                s32 i;
                u8 *player;
                for (i = 0, player = frontend_hero_list[0]; i < PLAYER_SLOT_COUNT; player = frontend_hero_list[++i]) {
                    if (player) {
                        s32 kind = D_003D7B48[*(s32 *)(player + 0x2F10)].kind;
                        if (kind && kind != 17) break;
                    }
                }
            }
            func_FB_0045D878();
            if (game_settings.sound) {
                u16 sound = help_message_table[help_message_state[0].index].sound;
                if ((s16)sound != -1 &&
                    (help_message_table[help_message_state[0].index].id != 0x3337 || game_settings.layout)) {
                    s32 id = sound & 0x7FFF;
                    u32 flag = ((u32)sound << 16) >> 31;
                    void *source = help_message_queue.events[index].source;
                    s32 available, size;

                    func_FB_004899B0((s32)&voice_stream_player, id, 2, &available, &size, 0);
                    if (available) {
                        help_message_state[0].handle = func_FB_00488E10((s32)&voice_stream_player, id, 2, source, flag);
                        if (help_message_state[0].handle != 0xFFFFFFFFu && source) {
                            func_FB_004890B0(help_message_queue.events[index].x, help_message_queue.events[index].y, &voice_stream_player, help_message_state[0].handle);
                            func_FB_00489120((s32)&voice_stream_player, help_message_state[0].handle, help_message_queue.events[index].nearDist, help_message_queue.events[index].farDist);
                        }
                    }
                }
            }
            if (help_message_state[0].record >= 0) {
                updateRecord(help_message_state[0].record);
            }
            func_FB_0045DD90();
            if ((game_settings.text && help_message_state[0].line != -1) || help_message_state[0].handle != 0xFFFFFFFFu) {
                if (help_message_state[0].line != -1) {
                    u32 length = libc_strlen(help_message_table[help_message_state[0].line].text);
                    help_message_state[0].duration = length << 3;
                }
                func_FB_0045D860(1);
                return;
            }
        }
        break;
    case 1:
        if (help_message_state[0].line != -1) func_FB_0047A5B8(0, 17, 0);
        if (func_FB_0045D750() || func_FB_0045D7E0()) func_FB_0045D4B8();
        break;
    case 2:
        if (!help_message_state[0].pending || func_FB_00452B88(&help_message_state[0].delay)) {
            func_FB_0045D860(0);
            func_FB_0045D560();
        }
        break;
    }
}


