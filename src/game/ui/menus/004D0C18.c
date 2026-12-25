#include "common.h"
#include "names/game.h"

extern s32 text_get(s32);
extern void func_004A1310(void *arg0);
extern void func_004A1358(void *arg0);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 func_004E0858(void);
extern s32 func_004E21D8(u32 index, s32 param_a, s32 param_b);
extern s32 gui_element_set_text(s32 handle, u32 value);
extern s32 gui_context_current(void);
extern u8 D_003D95C8[];
extern s32 D_2219A0;
extern u8 D_31A960[];

/* Moves the cheat menu selection when it has at least two rows, shows the new row's title (a
   locked text if locked), plays the move sound and marks dirty bits 2 and 4. */
void func_004D0C18(s32 forward) {
    u8 *rec;
    u8 *q;
    u8 *p;
    u8 *e;
    s32 label;

    rec = D_31A960 + gui_context_current() * 0x1A4;
    q = rec + 0x138;
    if (*(s32 *)(q + 0x50) >= 2) {
        if (forward != 0) {
            func_004A1358(q);
        } else {
            func_004A1310(q);
        }
        p = rec + 0x138;
        e = D_003D95C8 + *(s32 *)(p + 0x54) * 0x78;
        if (e[4] == 0) {
            label = ui_id_offset(&D_2219A0, 0xF);
            gui_element_set_text(label, text_get(*(s32 *)(D_003D95C8 + *(s32 *)(p + 0x54) * 0x78 + 0x10)));
        } else {
            label = ui_id_offset(&D_2219A0, 0xF);
            gui_element_set_text(label, text_get(0x16F));
        }
        func_004E21D8(0, 0, 0);
        func_004E0858();
        *(s32 *)(rec + 8) |= 6;
    }
}
