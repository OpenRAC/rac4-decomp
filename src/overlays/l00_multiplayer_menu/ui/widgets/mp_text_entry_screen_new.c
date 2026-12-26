#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 func_L00_005C9F50(s32);
extern void mp_widget_desc_set(void *arg0, u32 arg1, s32 arg2, char *arg3);
extern void mp_text_row_desc_set(void *record, u32 param_a, s32 param_b, s32 text_a, s32 param_c, s32 text_b);
extern void *mp_screen_new(void *arg0);
extern void mp_screen_create_widgets(void *, void *);
extern u8 mp_text_entry_screen_vtable[];

/* Constructs the text entry screen: sets its vtable, result, color base and widget memory, and
   builds its widgets from stack descriptors. */
void *mp_text_entry_screen_new(void *screen) {
    u8 recA[0x110];
    u8 recB[0x110];
    u8 recC[0x40];
    u8 recD[0x40];
    u8 recE[0x1D0];
    u8 *s1;
    s32 r1;
    s32 w1;
    s32 w2;
    s32 r2;
    u8 *pe;

    s1 = (u8 *)screen;
    mp_screen_new(screen);
    *(void **)(s1 + 0x58) = mp_text_entry_screen_vtable;
    *(u32 *)(s1 + 0x238) = 0xFFFFFFFF;
    *(s32 *)(s1 + 0x23C) = 0x1D;
    *(s32 *)(s1 + 0x240) = 0x51000000;
    *(u8 **)(s1 + 0x24C) = s1 + 0x364;
    r1 = func_L00_005C9F50(0xFDF);
    *(s32 *)recA = -1;
    mp_widget_desc_set(recA, 0xFFFFFFFF, 0, 0);
    mp_text_row_desc_set(recA, 0xFFFFFFFF, 0, 0, 0x5100000F, r1);
    w1 = *(s32 *)(s1 + 0x240) | 0xD;
    *(s32 *)recB = -1;
    mp_widget_desc_set(recB, 0xFFFFFFFF, 0, 0);
    mp_text_row_desc_set(recB, 0xFFFFFFFF, 0, 0, w1, 0);
    *(s32 *)recC = -1;
    mp_widget_desc_set(recC, 0xFFFFFFFF, 0, 0);
    w2 = *(s32 *)(s1 + 0x240) | 8;
    *(s32 *)recC = 0;
    r2 = func_L00_005C9F50(0x177);
    *(s32 *)recD = -1;
    mp_widget_desc_set(recD, 0xFFFFFFFF, w2, (char *)r2);
    *(s32 *)recE = -1;
    *(s32 *)recD = 0;
    pe = recE;
    mp_widget_desc_set(pe, 0xFFFFFFFF, 0, 0);
    *(s32 *)(pe + 0x40) = -1;
    *(s32 *)(recE + 0x44) = 4;
    *(void **)(recE + 0x48) = recA;
    *(void **)(recE + 0x4C) = recB;
    *(void **)(recE + 0x50) = recC;
    *(void **)(recE + 0x54) = recD;
    mp_screen_create_widgets(s1, recE);
    *(f32 *)(s1 + 0x264) = -1.0f;
    *(f32 *)(s1 + 0x260) = -1.0f;
    return s1;
}
