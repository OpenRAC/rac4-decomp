#include "common.h"
#include "names/game.h"

void hud_popup_message_fade(void);
void func_004A47A0(void);
void hud_popup_time_fade(void);
void func_004A49E0(void);
void func_004A4BC0(void);
s32 gui_context_current(void);

extern s32 D_307B58_[];
#define D_307B58 (D_307B58_[0])

/* Runs the current player's popup updates selected by the record's flag bits. */
void hud_popup_update(void) {
    s32 *flags;

    flags = (s32 *)((u32)&D_307B58 + ((u32)gui_context_current() * 0xECU));
    if (*flags & 1) {
        hud_popup_message_fade();
    }
    if (*flags & 2) {
        func_004A47A0();
    }
    if (*flags & 4) {
        hud_popup_time_fade();
    }
    if (*flags & 8) {
        func_004A49E0();
    }
    if (*flags & 0x10) {
        func_004A4BC0();
    }
}
