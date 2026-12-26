#include "common.h"
#include "pal/message_queue.h"
#include "names/pal/core.h"
#include "names/pal/frontbin.h"
#include "names/pal/resident_data.h"

extern State help_message_state[];
extern Queue help_message_queue;
extern s32 frontend_pending_game_state, local_play_mode;
extern Message *help_message_table;
extern Slot D_003D7B08[];
extern u8 *frontend_hero_list[];
extern s32 voice_stream_player;

extern s32 func_FB_004535C8(s16 *);
extern void func_FB_0045E2B8(void);
extern void func_FB_0045E2A0(s32);
extern u32 func_FB_0045E808(void);
extern s32 func_FB_0045E420(s32);
extern void func_FB_0045E7D0(void);
extern s32 func_FB_0045E0E0(s32);
extern s32 func_FB_0045E310(s32);
extern void func_FB_0048B038(s32, s32, s32, s32 *, s32 *, s32);
extern u32 func_FB_0048A498(s32, s32, s32, void *, u32);
extern s32 func_FB_0048A738(f32, f32, void *, u32);
extern s32 func_FB_0048A7A8(s32, s32, f32, f32);
extern s32 func_FB_0045E840(void);
extern s32 func_FB_0047B9F8(s32, s32, s32);
extern s32 func_FB_0045E190(void);
extern s32 func_FB_0045E220(void);
extern void func_FB_0045DEF8(void);
extern void func_FB_0045DFA0(void);

/* Process the next frontend message and its sound and subtitle timers. */
void help_message_update(void)
{
    if (!help_message_state[0].active) {
        if (func_FB_004535C8(&help_message_state[0].wait)) {
            help_message_state[0].active = 1;
        }
        return;
    }
    if (game_state != 0 && game_state != 4) return;
    if (!game_settings.sound) func_FB_0045E2B8();
    help_message_state[0].age++;
    switch (help_message_state[0].mode) {
    case 0:
        if (help_message_state[0].pending) {
            func_FB_0045E2A0(2);
            return;
        }
        while (!func_FB_0045E840()) {
            s32 index = func_FB_0045E808();
            if (help_message_queue.events[index].id == -1 || (help_message_state[0].index = func_FB_0045E420(help_message_queue.events[index].id)) == -1) {
                func_FB_0045E7D0();
                continue;
            }

            help_message_state[0].id = help_message_queue.events[index].id;
            help_message_state[0].record = help_message_queue.events[index].record;
            help_message_state[0].line = -1;
            if (!game_settings.layout && help_message_table[help_message_state[0].index].single != -1) {
                help_message_state[0].line = func_FB_0045E420(help_message_table[help_message_state[0].index].single);
                if (func_FB_0045E0E0(help_message_queue.events[index].id)) {
                    func_FB_0045E310(help_message_queue.events[index].id);
                } else if (help_message_state[0].line != -1) {
                    func_FB_0045E310(help_message_table[help_message_state[0].index].single);
                }
            }
            if (help_message_state[0].line == -1 && frontend_pending_game_state == 0 && local_play_mode == 1 && help_message_table[help_message_state[0].index].special != -1) {
                help_message_state[0].line = func_FB_0045E420(help_message_table[help_message_state[0].index].special);
                if (func_FB_0045E0E0(help_message_queue.events[index].id)) {
                    func_FB_0045E310(help_message_queue.events[index].id);
                } else if (help_message_state[0].line != -1) {
                    func_FB_0045E310(help_message_table[help_message_state[0].index].special);
                }
            }
            if (help_message_state[0].line == -1 && help_message_table[help_message_state[0].index].normal != -1) {
                help_message_state[0].line = func_FB_0045E420(help_message_table[help_message_state[0].index].normal);
                if (func_FB_0045E0E0(help_message_queue.events[index].id)) {
                    func_FB_0045E310(help_message_queue.events[index].id);
                } else if (help_message_state[0].line != -1) {
                    func_FB_0045E310(help_message_table[help_message_state[0].index].normal);
                }
            }
            if (help_message_state[0].line != -1) {
                s32 i;
                u8 *player;
                for (i = 0, player = frontend_hero_list[0]; i < PAL_PLAYER_SLOT_COUNT; player = frontend_hero_list[++i]) {
                    if (player) {
                        s32 kind = D_003D7B08[*(s32 *)(player + 0x2F10)].kind;
                        if (kind && kind != 17) break;
                    }
                }
            }
            func_FB_0045E2B8();
            if (game_settings.sound) {
                u16 sound = help_message_table[help_message_state[0].index].sound;
                if ((s16)sound != -1 &&
                    (help_message_table[help_message_state[0].index].id != 0x3337 || game_settings.layout)) {
                    s32 id = sound & 0x7FFF;
                    u32 flag = ((u32)sound << 16) >> 31;
                    void *source = help_message_queue.events[index].source;
                    s32 available, size;

                    func_FB_0048B038((s32)&voice_stream_player, id, 2, &available, &size, 0);
                    if (available) {
                        help_message_state[0].handle = func_FB_0048A498((s32)&voice_stream_player, id, 2, source, flag);
                        if (help_message_state[0].handle != 0xFFFFFFFFu && source) {
                            func_FB_0048A738(help_message_queue.events[index].x, help_message_queue.events[index].y, &voice_stream_player, help_message_state[0].handle);
                            func_FB_0048A7A8((s32)&voice_stream_player, help_message_state[0].handle, help_message_queue.events[index].nearDist, help_message_queue.events[index].farDist);
                        }
                    }
                }
            }
            if (help_message_state[0].record >= 0) {
                updateRecord(help_message_state[0].record);
            }
            func_FB_0045E7D0();
            if ((game_settings.text && help_message_state[0].line != -1) || help_message_state[0].handle != 0xFFFFFFFFu) {
                if (help_message_state[0].line != -1) {
                    u32 length = libc_strlen(help_message_table[help_message_state[0].line].text);
                    u32 frames = length << 5;
                    length <<= 3;
                    frames += length;
                    help_message_state[0].duration = (frames + 2) / 6;
                }
                func_FB_0045E2A0(1);
                return;
            }
        }
        break;
    case 1:
        if (help_message_state[0].line != -1) func_FB_0047B9F8(0, 17, 0);
        if (func_FB_0045E190() || func_FB_0045E220()) func_FB_0045DEF8();
        break;
    case 2:
        if (!help_message_state[0].pending || func_FB_004535C8(&help_message_state[0].delay)) {
            func_FB_0045E2A0(0);
            func_FB_0045DFA0();
        }
        break;
    }
}
