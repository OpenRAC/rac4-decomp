#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x8];
    s32 card_type;
    s32 free_kb;
    s32 card_status;
    s32 formatted;
    s16 save_slot;
    u8 pad1A[0x1C4 - 0x1A];
    s32 state;
    s32 pad1C8;
    s32 queued_state;
    s32 queued_port;
} CardJob;

typedef struct {
    u8 pad0[0x1A4];
    u32 pressed_buttons;
} PadState;

typedef struct { int value; int flag; } Entry;
typedef struct { int pad[2]; Entry entries[10]; int index; int pad5c; int count; int pad64[2]; unsigned char disabled; } Queue;

s32 D_0021E26C[1] = {0};
s32 intro_banner_state = 0;
s32 intro_banner_frames = 0;
s32 intro_banner_skip_requested = 0;
f32 intro_banner_text_scale = 1.0f;
extern CardJob memcard_state_pal;
extern u8 widescreen_enabled[];
extern PadState *first_player_pad;
extern s32 D_0021DD08;
extern s32 cutscene_skip_flags;
extern char intro_banner_text_buffer[];
extern char intro_banner_text_format[];
extern Queue popup_queue;

extern void font_select(s32);
extern const char *text_get(s32);
extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern void text_window_init(void *, int, int, int, int, int, int, int, int);
extern void font_draw_wrapped_text(void *, s64, s32, s32, s64, f32, f32);
extern int popup_queue_push_ntsc(Queue *q, int value);
extern int popup_queue_show_next(char *p);

static inline void func_00438C68_stop(void)
{
    memcard_state_pal.card_status = 0;
    if (memcard_state_pal.queued_state < 0) {
        memcard_state_pal.queued_port = 0;
        memcard_state_pal.queued_state = 7;
    }
}

static inline void func_00438C68_next(s32 state)
{
    intro_banner_frames = 0;
    intro_banner_state = state;
}

/* Fades a banner in and out and steps a small state machine kept in `intro_banner_state`. */
void intro_banner_update(void)
{
    u8 buf[0x20];
    s32 color;

    if (intro_banner_frames < 0x7D) {
        color = (intro_banner_frames - 12) * 0xE0 / 50;
    } else {
        color = (0xEE - intro_banner_frames) * 0xE0 / 50;
    }
    if (color < 0) {
        color = 0;
    }
    intro_banner_frames++;
    if (color > 0xE0) {
        color = 0xE0;
    }
    color = 0x80000000 | (color << 16) | (color << 8) | color;
    font_select(1);

    switch (intro_banner_state) {
    case 0:
        D_0021E26C[0] = 1;
        if (memcard_state_pal.state != 2 || memcard_state_pal.queued_state >= 0) {
            intro_banner_state = 1;
        }
        break;
    case 1:
    case 2:
    case 3:
        D_0021E26C[0] = 1;
        if (memcard_state_pal.state == 2 && memcard_state_pal.queued_state < 0) {
            if (memcard_state_pal.card_type != 2
                || (memcard_state_pal.formatted != 0 && memcard_state_pal.save_slot < -1 && memcard_state_pal.free_kb < 400)) {
                if (memcard_state_pal.card_type != 2) {
                    intro_banner_state = 2;
                } else if (memcard_state_pal.save_slot != -4) {
                    intro_banner_state = 3;
                }
                func_00438C68_stop();
            } else {
                func_00438C68_stop();
                func_00438C68_next(4);
            }
        }
        if (intro_banner_frames >= 0x4C && (first_player_pad->pressed_buttons & 0xFFFF0FFF)) {
            func_00438C68_stop();
            func_00438C68_next(4);
        }
        if (intro_banner_state == 2) {
            font_select(0);
            libc_sprintf(intro_banner_text_buffer, intro_banner_text_format, text_get(0x19E), text_get(0x24F));
            text_window_init(buf, 0, 0x1E0, 0x2C, 0x1D4, 0x100, 0xC8, 0x10, 3);
            font_draw_wrapped_text(buf, 0x80B0B0B0LL, (s32)intro_banner_text_buffer, -1, 0x80000000LL, 1.0f, 1.0f);
        } else if (intro_banner_state == 3) {
            font_select(0);
            libc_sprintf(intro_banner_text_buffer, intro_banner_text_format, text_get(0x199), text_get(0x24F));
            text_window_init(buf, 0, 0x1E0, 0x2C, 0x1D4, 0x100, 0xC8, 0x10, 3);
            font_draw_wrapped_text(buf, 0x80B0B0B0LL, (s32)intro_banner_text_buffer, -1, 0x80000000LL, 1.0f, 1.0f);
        }
        break;
    case 4:
        if (D_0021DD08 == 1) {
            intro_banner_state = 7;
            break;
        }
        D_0021E26C[0] = 1;
        font_select(0);
        text_window_init(buf, 0, 0x1E0, 0x2C, 0x1D4, 0x100, 0x168, 0x10, 3);
        font_draw_wrapped_text(buf, color, (s32)text_get(0x243), -1, 0x80000000LL, 1.0f, 1.0f);
        font_select(2);
        text_window_init(buf, 0, 0x1E0, 0xC, 0x1F4, 0x100, 0xC8, 0x10, 3);
        font_draw_wrapped_text(buf, color, (s32)text_get(0x245), -1, 0x80000000LL, intro_banner_text_scale, intro_banner_text_scale);
        font_select(0);
        if (memcard_state_pal.save_slot == -1 && (first_player_pad->pressed_buttons & 0xFFFF0FFF)) {
            intro_banner_skip_requested = 1;
        }
        if (intro_banner_frames >= 0xFB) {
            if (intro_banner_skip_requested != 0) {
                func_00438C68_next(8);
            } else {
                func_00438C68_next(6);
            }
        }
        break;
    case 6:
        D_0021E26C[0] = 1;
        font_select(2);
        text_window_init(buf, 0, 0x1E0, 0x20, 0x1E0, 0x100, 0xC8, 0x15, 3);
        font_draw_wrapped_text(buf, color, (s32)text_get(0x1B75), -1, 0x80000000LL, 1.0f, 1.0f);
        font_select(0);
        if (memcard_state_pal.save_slot == -1 && (first_player_pad->pressed_buttons & 0xFFFF0FFF)) {
            func_00438C68_next(7);
            D_0021E26C[0] = 0;
            break;
        }
        if (intro_banner_frames >= 0xFB) {
            if (memcard_state_pal.save_slot == -1) {
                cutscene_skip_flags = 0;
            } else {
                cutscene_skip_flags = 0x80;
            }
            popup_queue.pad[0] = 1;
            if (widescreen_enabled[0]) {
                popup_queue_push_ntsc(&popup_queue, 0x17);
            } else {
                popup_queue_push_ntsc(&popup_queue, 0x18);
            }
            popup_queue_show_next((char *)&popup_queue);
            func_00438C68_next(7);
            D_0021E26C[0] = 0;
        }
        break;
    case 7:
        func_00438C68_next(8);
        break;
    case 8:
        D_0021E26C[0] = 0;
        if (memcard_state_pal.state == 2 && memcard_state_pal.queued_state < 0) {
            memcard_state_pal.queued_port = 0;
            memcard_state_pal.queued_state = 0x18;
        }
        break;
    }
}
