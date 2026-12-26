#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct PadRecord {
    u8 pad0[0x1A8];
    s32 buttons_pressed;
    u8 pad1[0x5C0 - 0x1AC];
} PadRecord;

extern void mp_preview_model_set_color(s32 arg0, s32 arg1);
extern void mp_menu_play_sound(s32 identifier);
extern PadRecord main_pad_short[];

/* Lets each joined player who is not ready step their second choice with up or down, wrapping
   within the count at +0x260. Does nothing unless the byte at +0x299 is set. */
void mp_join_update_second_choice(u8 *menu) {
    u32 i;
    s32 *choice;
    s32 *pads;
    u8 *ready;
    PadRecord *pad_records;
    s32 step;
    s32 buttons;

    if (menu[0x299] != 0) {
        i = 0;
        pad_records = main_pad_short;
        ready = menu + 0x294;
        choice = (s32 *)(menu + 0x284);
        pads = (s32 *)(menu + 0x264);
        for (; i < 4; i++) {
            s32 pad = pads[i];
            if (~pad != 0 && ready[i] == 0) {
                buttons = pad_records[pad].buttons_pressed;
                if (buttons & 0x4000) {
                    step = -1;
                } else if (buttons & 0x1000) {
                    step = 1;
                } else {
                    step = 0;
                }
                if (step != 0) {
                    mp_menu_play_sound(0x58);
                    choice[i] += step;
                    if (choice[i] < 0) {
                        choice[i] += *(s32 *)(menu + 0x260);
                    }
                    choice[i] %= *(s32 *)(menu + 0x260);
                    mp_preview_model_set_color(choice[i], i);
                }
            }
        }
    }
}
