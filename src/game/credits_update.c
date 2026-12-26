/* cflags: -O2 -G8 */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

struct Flags {
    u8 pad0[0x1A0];
    u64 buttons;
};

typedef struct {
    s32 offset, size;
} Resource;

typedef struct {
    u8 pad0[0x69C];
    s32 base;
    Resource intro[6];
    Resource pages[9];
} Table;

typedef struct {
    s32 buffers[3];
    u8 padC[0x10];
    s16 current;
    s16 page;
    u8 pad20[0x2];
    s16 index;
    s16 previous;
    s16 changed;
    s16 phase;
    u8 pad2A[0x2];
    s32 delay;
    s32 remaining;
    s32 step;
    u8 pad38[0x340];
    s32 stride;
    s32 base;
    f32 position;
    f32 speed;
    s32 width;
    f32 scale;
    s32 height;
} State;

extern struct Flags *first_player_pad;
extern u8 D_002214D0;
extern State credits_state;
extern char popup_queue[];
extern s16 D_0020694C[];
extern s32 screen_info[];
extern s32 credits_line_count[];
extern u8 language_setting[];
extern Table disc_file_table;
extern f32 D_002211D0;
s32 credits_voice_stream_handle = -1;

extern s32 popup_queue_show_next(char *);
extern void func_004455F8(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void timed_entry_set(s32, s32, s32, s32, s32, s32, s32, s32, s32 *, s32, s32);
extern void disc_read_wait(s32);
extern u32 disc_read_blocking(s32, u32, u32, u32, u32, s32, s32);
extern u32 voice_stream_play(s32, s32, s32, void *, u32);
extern void text_screen_fix_table(void);
extern s32 timer_tick(s32 *);
extern f32 math_approach(f32 *, f32, f32);
/* This wrapper returns the status from `timer_tick` unchanged. */
extern s32 timed_entry_timer_tick(void);
extern void credits_advance_entry(void);
extern s32 voice_stream_get_state(s32, s32, s32 *);
extern s32 voice_stream_stop(void *, u32, f32);
extern s32 sound_update(void);
extern s32 game_state_request_previous(s32, s32);

/* Configure the scrolling entries, alternate page buffers, and finish the fade. */
void credits_update(void)
{
    s32 values[10];
    s32 index;

    if ((u16)(credits_state.phase - 1) < 6 && (first_player_pad->buttons & 0xF000000000UL))
        credits_state.phase = 7;

    switch (credits_state.phase) {
    case 0:
        credits_state.phase = 2;
        credits_state.changed = 0;
        break;
    case 1:
        if (!popup_queue_show_next(popup_queue))
            credits_state.phase = 2;
        break;
    case 2:
        if (D_0020694C[0])
            break;
        index = 0;
        func_004455F8(values, 100, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        timed_entry_set(0, 0x3788, 0x3788, 1, 0, 160, 0, 1, values, 4, index++);
        func_004455F8(values, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32);
        timed_entry_set(0x3788, 0x3789, 0x381E, 2, 40, 80, 1, 10, values, 2, index++);
        func_004455F8(values, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        timed_entry_set(0x3788, 0, 0, 3, 40, 80, 0, 0, values, 0, index++);
        func_004455F8(values, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32);
        timed_entry_set(0x3788, 0x381F, 0x3822, 4, 40, 80, 1, 10, values, 2, index++);
        func_004455F8(values, 100, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        timed_entry_set(0, 0x3823, 0x3823, 5, 0, 160, 0, 1, values, 1, index++);
        func_004455F8(values, 50, 65, 50, 50, 50, 50, 0, 0, 0, 0);
        timed_entry_set(0x3824, 0x3825, 0x382A, 6, 40, 80, 1, 6, values, 5, index++);
        func_004455F8(values, 70, 70, 70, 100, 0, 0, 0, 0, 0, 0);
        timed_entry_set(0x382B, 0x382C, 0x382F, 7, 40, 80, 1, 4, values, 5, index++);
        func_004455F8(values, 200, 100, 0, 0, 0, 0, 0, 0, 0, 0);
        timed_entry_set(0x382B, 0x3830, 0x3831, 8, 40, 80, 1, 2, values, 5, index++);
        func_004455F8(values, 95, 95, 110, 0, 0, 0, 0, 0, 0, 0);
        timed_entry_set(0x38AB, 0x3832, 0x3834, 9, 40, 80, 1, 3, values, 5, index++);
        func_004455F8(values, 100, 215, 0, 0, 0, 0, 0, 0, 0, 0);
        timed_entry_set(0x38AB, 0x3835, 0x3836, 10, 40, 80, 1, 2, values, 5, index++);
        func_004455F8(values, 300, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        timed_entry_set(0x38AB, 0x3837, 0x3837, 11, 40, 80, 1, 1, values, 5, index++);
        func_004455F8(values, 300, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        timed_entry_set(0x38AB, 0x3838, 0x3838, 12, 40, 80, 1, 1, values, 5, index++);
        func_004455F8(values, 300, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        timed_entry_set(0x38AB, 0x3839, 0x3839, 13, 40, 80, 1, 1, values, 5, index++);
        func_004455F8(values, 100, 100, 100, 0, 0, 0, 0, 0, 0, 0);
        timed_entry_set(0x38AB, 0x383A, 0x383C, 14, 40, 80, 1, 3, values, 5, index++);
        func_004455F8(values, 77, 77, 77, 86, 0, 0, 0, 0, 0, 0);
        timed_entry_set(0x383D, 0x383E, 0x3841, 15, 40, 80, 1, 4, values, 5, index++);
        func_004455F8(values, 165, 75, 65, 0, 0, 0, 0, 0, 0, 0);
        timed_entry_set(0x383D, 0x3842, 0x3844, 16, 40, 80, 1, 3, values, 5, index++);
        func_004455F8(values, 65, 130, 65, 65, 0, 0, 0, 0, 0, 0);
        timed_entry_set(0x383D, 0x3845, 0x3848, 17, 40, 80, 1, 4, values, 5, index++);
        func_004455F8(values, 65, 130, 65, 65, 0, 0, 0, 0, 0, 0);
        timed_entry_set(0x383D, 0x3849, 0x384C, 18, 40, 80, 1, 4, values, 5, index++);
        func_004455F8(values, 65, 120, 0, 0, 0, 0, 0, 0, 0, 0);
        timed_entry_set(0x383D, 0x384D, 0x384E, 19, 40, 80, 1, 4, values, 5, index++);
        func_004455F8(values, 65, 65, 65, 65, 65, 0, 0, 0, 0, 0);
        timed_entry_set(0x3881, 0x3882, 0x3886, 20, 40, 80, 1, 5, values, 5, index++);
        func_004455F8(values, 120, 120, 0, 0, 0, 0, 0, 0, 0, 0);
        timed_entry_set(0x387E, 0x387F, 0x3880, 21, 40, 80, 1, 2, values, 5, index++);
        func_004455F8(values, 100, 100, 110, 0, 0, 0, 0, 0, 0, 0);
        timed_entry_set(0x3887, 0x3888, 0x388A, 22, 40, 80, 1, 3, values, 5, index++);
        func_004455F8(values, 100, 110, 100, 0, 0, 0, 0, 0, 0, 0);
        timed_entry_set(0x3887, 0x388B, 0x388D, 23, 40, 80, 1, 3, values, 5, index++);
        func_004455F8(values, 80, 100, 140, 0, 0, 0, 0, 0, 0, 0);
        timed_entry_set(0x3887, 0x388E, 0x3890, 24, 40, 80, 1, 3, values, 5, index++);
        func_004455F8(values, 90, 100, 115, 0, 0, 0, 0, 0, 0, 0);
        timed_entry_set(0x3887, 0x3891, 0x3893, 25, 40, 80, 1, 3, values, 5, index++);
        func_004455F8(values, 100, 100, 0, 0, 0, 0, 0, 0, 0, 0);
        timed_entry_set(0x3887, 0x3894, 0x3895, 26, 40, 80, 1, 2, values, 5, index++);
        func_004455F8(values, 140, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        timed_entry_set(0, 0x38A9, 0x38A9, 27, 0, 140, 0, 1, values, 3, index++);
        func_004455F8(values, 140, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        timed_entry_set(0, 0x3896, 0x3896, 28, 0, 140, 0, 1, values, 3, index++);
        func_004455F8(values, 80, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        timed_entry_set(0, 0x384F, 0x384F, 29, 0, 170, 0, 1, values, 3, index++);
        func_004455F8(values, 80, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        timed_entry_set(0, 0x3850, 0x3850, 30, 0, 170, 0, 1, values, 3, index++);
        func_004455F8(values, 200, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        timed_entry_set(0, 0x3898, 0x3898, 31, 0, 110, 0, 1, values, 5, index++);
        func_004455F8(values, 60, 60, 60, 60, 60, 0, 0, 0, 0, 0);
        timed_entry_set(0x3899, 0x389A, 0x389E, 32, 40, 80, 1, 5, values, 5, index++);
        func_004455F8(values, 70, 70, 70, 100, 0, 0, 0, 0, 0, 0);
        timed_entry_set(0x3899, 0x389F, 0x38A2, 33, 40, 80, 1, 4, values, 5, index++);
        func_004455F8(values, 70, 70, 70, 100, 0, 0, 0, 0, 0, 0);
        timed_entry_set(0x3899, 0x38A3, 0x38A6, 34, 40, 80, 1, 4, values, 5, index++);
        func_004455F8(values, 200, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        timed_entry_set(0x3899, 0x38A7, 0x38A8, 35, 40, 80, 0, 1, values, 10, index++);
        func_004455F8(values, 200, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        timed_entry_set(0, 0x38AA, 0x38AA, 36, 0, 110, 0, 1, values, 6, index++);
        credits_line_count[0] = index;
        credits_state.position = screen_info[0];
        credits_state.speed = 0.10869565f;
        credits_state.index = -1;
        credits_state.previous = -1;
        credits_state.scale = 0.03f;
        credits_state.step = -1;
        credits_state.base = 460;
        credits_state.stride = 10;
        credits_state.width = 8;
        credits_state.height = 18;
        credits_state.page = 0;
        credits_state.current = 0;
        credits_state.delay = 0;
        credits_state.remaining = 0;
        disc_read_wait(1);
        disc_read_blocking(0, credits_state.buffers[2], disc_file_table.intro[language_setting[0]].offset + disc_file_table.base,
                      disc_file_table.intro[language_setting[0]].size, 0, 0, 0);
        credits_state.phase = 3;
        credits_voice_stream_handle = voice_stream_play((s32)&D_002214D0, 10, 6, NULL, 4);
        break;
    case 3:
        if (!D_0020694C[0]) {
            text_screen_fix_table();
            credits_state.phase = 4;
        }
        break;
    case 4:
        disc_read_wait(1);
        disc_read_blocking(0, credits_state.buffers[credits_state.current], disc_file_table.pages[credits_state.page].offset + disc_file_table.base,
                      disc_file_table.pages[credits_state.page].size, 0, 0, 0);
        credits_state.phase = 5;
        break;
    case 5:
        if (!D_0020694C[0] && timer_tick(&credits_state.delay)) {
            credits_state.changed = 1;
            credits_state.current ^= 1;
            if (++credits_state.page >= 9)
                credits_state.page -= 9;
            disc_read_wait(1);
            disc_read_blocking(0, credits_state.buffers[credits_state.current], disc_file_table.pages[credits_state.page].offset + disc_file_table.base,
                          disc_file_table.pages[credits_state.page].size, 0, 0, 0);
            credits_state.phase = 6;
        }
        break;
    case 6:
        math_approach(&D_002211D0, 0.0f, 0.06666667f);
        if (timed_entry_timer_tick()) {
            credits_advance_entry();
            if (credits_state.phase != 7 && credits_state.step % 3 == 2)
                credits_state.phase = 5;
        }
        break;
    case 7:
        if (voice_stream_get_state((s32)&D_002214D0, credits_voice_stream_handle, NULL))
            voice_stream_stop(&D_002214D0, credits_voice_stream_handle, 1.0f);
        while (voice_stream_get_state((s32)&D_002214D0, credits_voice_stream_handle, NULL))
            sound_update();
        game_state_request_previous(0, 0);
        credits_state.phase = 0;
        break;
    }
    sound_update();
}
