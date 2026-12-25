#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
extern void func_00497980(int);
extern void func_004BAD50(int);
extern s32 ui_id_offset(s32 *, s32);
extern s32 gui_element_set_text(s32, const char *);
extern int av_options_page;
extern int D_003D95AC[];
unsigned char D_0021F8DA = 0;
extern unsigned char D_0021F8D8;
extern int progressive_scan;
extern char D_0030A4E0[];
/* Select the panel mode and refresh its displayed text. */
void func_004BACD8(int accepted)
{
    s32 element;
    if (!accepted) {
        func_00497980(4);
        func_004BAD50(0);
    } else
        func_00497980(11);
    D_0021F8DA = 0;
    D_0021F8D8 = 0;
    element = ui_id_offset(&av_options_page, D_003D95AC[0]);
    gui_element_set_text(element, D_0030A4E0 + progressive_scan * 48);
}

extern void func_004985F0(int);
extern void func_004BBB50(int);
extern s32 func_004A2798(s32 *, s32);
extern s32 func_005062D0(s32, const char *);
extern int D_002218E0;
extern int D_003D9624[];
extern unsigned char D_0021F978;
extern int D_0021DEF4;
extern char D_0030A4E0[];

extern s32 func_004983E8(s32 mode);
extern s32 gui_context_current(void);
extern void func_0049B208(s32 context);
extern void func_004BA820(s32 direction);
extern void func_004BA7A0(s32 direction);
extern void func_004BA928(void);

/* Unless a display-mode change is pending, reads menu input 6 and acts on it: back, tab changes
   or closing the menus. */
void func_004BA888(void)
{
    if (!D_0021F8DA) {
        s32 direction = 0;
        switch (func_004983E8(6)) {
        case 2:
            func_0049B208(gui_context_current());
            break;
        case 7:
            direction = 1;
        case 1:
        case 8:
            func_004BA820(direction);
            break;
        case 5:
            direction = 1;
        case 6:
            func_004BA7A0(direction);
            break;
        case 13:
            func_004BA928();
            break;
        }
    }
}
