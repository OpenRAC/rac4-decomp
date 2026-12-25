#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern s32 text_get(s32);
extern void func_00497980(s32 arg0);
extern void func_0049E790(s32, const char *, void (*)(s32), s32, s32, s32, s32, f32);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void func_004BAD50(s32 a0);
extern void func_004BAC90(s32 arg0);
extern s32 gui_element_set_text(u32, const char *);
extern s32 gui_context_current(void);
extern s32 progressive_scan;
extern int D_003D95AC[];
extern s32 av_options_page;
extern s8 D_0030A360[];
extern u8 D_0030A4E0[];

/* When arg0 is set, either opens a prompt built from string 0x50A or resets via func_004BAD50, then shows the D_0030A4E0 slot for `progressive_scan`. */
void func_004BA3B0(s32 arg0) {
    if (arg0 != 0) {
        if (progressive_scan == 0) {
            func_00497980(7);
            libc_sprintf(D_0030A360, (s8 *)text_get(0x50A), 0xF);
            func_0049E790(gui_context_current(), (const char *)D_0030A360, func_004BAC90, 3, 0, 0, 0, -1.0f);
        } else {
            func_004BAD50(0);
            func_00497980(0x10);
        }
    }
    gui_element_set_text(ui_id_offset(&av_options_page, D_003D95AC[0]), (const char *)(progressive_scan * 0x30 + D_0030A4E0));
}
