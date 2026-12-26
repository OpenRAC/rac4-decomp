#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Widget Widget;
typedef struct WidgetVt {
    u8 pad0[0x20];
    void (*setState)(Widget *, s32, s32);
    u8 pad24[0x48 - 0x24];
    void (*setScale)(Widget *, f32, f32);
    u8 pad4C[0xE8 - 0x4C];
    void (*setText)(Widget *, char *);
} WidgetVt;
struct Widget {
    u8 pad0[0x58];
    WidgetVt *vt;
};

typedef struct MpResultsMenu {
    u8 pad0[0xC8];
    Widget *xC8;
    Widget *xCC[5];
    u8 padE0[0x240 - 0xE0];
    s32 element_id_base;
    u8 pad244[0x4B1 - 0x244];
    u8 x4B1[0x50];
} MpResultsMenu;

typedef struct Pair {
    s32 a;
    char *b;
} Pair;

typedef struct Pairs {
    Pair p[3];
} Pairs;

extern char mp_results_blank_text[];
extern u8 game_settings[];

extern void mp_screen_setup_frame_pal(MpResultsMenu *, s32, u32);
extern void mp_screen_start_widgets(MpResultsMenu *);
extern void *libc_memset(void *, s32, s32);
extern char *text_get(s32);
extern s32 gui_element_set_text_level_pal(s32, char *);
extern void mp_results_reset_cells(MpResultsMenu *);
extern void mp_results_fill(MpResultsMenu *);

/* Opens the results screen: sets the title and footer prompts, hides the table cells, fills them
   in and clears the screen's 0x50-byte state. */
void mp_results_open(MpResultsMenu *menu) {
    Pairs prompts;
    Pairs prompt_init;
    u32 i;
    s32 j;

    mp_screen_setup_frame_pal(menu, 0x1A, 0xFFFFFFFF);
    menu->xC8->vt->setText(menu->xC8, mp_results_blank_text);
    menu->xC8->vt->setState(menu->xC8, 2, 0);
    mp_screen_start_widgets(menu);
    libc_memset(&prompt_init.p[0], 0, 8);
    prompt_init.p[0].a = 0x2C;
    prompt_init.p[0].b = text_get(0x240D);
    libc_memset(&prompt_init.p[1], 0, 8);
    prompt_init.p[1].a = 0x2B;
    prompt_init.p[1].b = mp_results_blank_text;
    libc_memset(&prompt_init.p[2], 0, 8);
    prompt_init.p[2].a = 0x2A;
    prompt_init.p[2].b = text_get(0x100);
    prompts = prompt_init;
    for (i = 0; i < 3; i++) {
        gui_element_set_text_level_pal(menu->element_id_base | prompts.p[i].a, prompts.p[i].b);
    }
    if (game_settings[0xBD] == 2) {
        for (j = 0; j < 5; j++) {
            menu->xCC[j]->vt->setScale(menu->xCC[j], 0.9f, 0.9f);
        }
    }
    mp_results_reset_cells(menu);
    mp_results_fill(menu);
    libc_memset(menu->x4B1, 0, 0x50);
}
