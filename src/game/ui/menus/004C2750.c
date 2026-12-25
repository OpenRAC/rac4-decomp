#include "common.h"
#include "names/core.h"
#include "names/game.h"

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern s32 func_004978C0(s32 i);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 gui_element_set_color(s32 handle, u32 value);
extern s32 gui_context_current(void);
extern void *local_hero_get(s32 arg0);
extern u32 func_00549BB8(void *p, s32 idx);
extern int alpha_mod_total_count(char *a, int b);
extern s32 alpha_mod_allows_weapon(s32 item, s32 mode);
extern s8 D_0021F9B0[];
extern s8 D_0021F9B8[];
extern s32 D_003D22E0[];
extern s32 D_003D2320[];
extern s32 D_221888;
extern u8 D_30B7F8[];

/* Colours the eight slot rows by availability and prints each slot's count. */
void func_004C2750(void) {
    s32 idx = gui_context_current();
    u8 *p = D_30B7F8 + idx * 0x74;
    u8 *q = local_hero_get(idx);
    s32 item = func_004978C0(*(s32 *)(p + 0xC));
    s32 i;

    for (i = 0; i < 8; i++) {
        s32 n = alpha_mod_total_count(*(char **)(q + 0x26E4), i + 1);
        s32 cnt = func_00549BB8(*(void **)(q + 0x26E4), i + 1);

        if (n > 0) {
            if (alpha_mod_allows_weapon(item, i + 1) != 0) {
                if (*(s32 *)p == 2 && *(s32 *)(p + 0x18) == i) {
                    gui_element_set_color(ui_id_offset(&D_221888, D_003D22E0[i * 2]), 0x80D0D0D0);
                    gui_element_set_color(ui_id_offset(&D_221888, D_003D2320[i]), 0x80D0D0D0);
                } else {
                    gui_element_set_color(ui_id_offset(&D_221888, D_003D22E0[i * 2]), 0x80808080);
                    gui_element_set_color(ui_id_offset(&D_221888, D_003D2320[i]), 0x80808080);
                }
            } else {
                gui_element_set_color(ui_id_offset(&D_221888, D_003D22E0[i * 2]), 0x80404040);
                gui_element_set_color(ui_id_offset(&D_221888, D_003D2320[i]), 0x80404040);
            }
            if (cnt >= 100) {
                libc_sprintf((s8 *)(p + 0x38 + i * 4), D_0021F9B8);
            } else {
                libc_sprintf((s8 *)(p + 0x38 + i * 4), D_0021F9B0, cnt);
            }
        }
    }
    *(s32 *)(p + 8) &= ~0x20;
}
