/* PAL donor: src/pal/overlays/l00_multiplayer_menu/ui/screens/mp_two_list_screen_populate.c at 4e2a09e9a934ff532f731abd12de293f5320433d. */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
typedef struct Widget {
    u8 pad00[0x58];
    void *vtable;
} Widget;
typedef struct {
    u8 pad00[0xB0];
    Widget *widgets[(0x240 - 0xB0) / 4];
    s32 element_id_base;
} MultiplayerScreen;
#include "vu0.h"

typedef struct {
    MultiplayerScreen menu;
    u8 pad244[0x1C];
    s32 *first, *second;
    s32 f268;
    u32 count;
    u8 enabled[7], pending;
} Screen;

typedef struct {
    u8 pad00[0x20];
    s32 (*setState)(Widget *, s32, s32);
    u8 pad24[0x5C];
    s32 (*setItems)(Widget *, s32, void *);
    u8 pad84[0x20];
    void (*setValue)(Widget *, s32);
    u8 padA8[4];
    u8 padAC[0x20];
    s32 (*disable)(Widget *, s32);
} ListMethods;

typedef struct {
    s32 id;
    const char *text;
} Label;

extern s32 mp_preview_skin, mp_preview_model_value;
extern void mp_screen_start_widgets(MultiplayerScreen *);
extern void mp_screen_set_selection(MultiplayerScreen *, s32, s32);
extern void mp_screen_set_image(MultiplayerScreen *, s32, s32, s32, u32);
extern vu0_q D_L00_00221700;
vu0_q *D_L00_00221710 __attribute__((weak)) = &D_L00_00221700;
extern s32 mp_menu_play_sound(s32);
extern void mp_screen_push_layer(u8 *);
extern void mp_screen_open_frame(void *, s32, u32);
extern s32 gui_element_set_position_mp_menu(s32, f32, f32);
extern void *libc_memset(void *, s32, u32);
extern const char *text_get(s32);
extern s32 gui_element_set_text_level(s32, u32);
extern const char *mp_get_team_name_text(s32);
extern s32 mp_skin_count(void);
extern s32 *mp_skin_names_get(void);
extern void mp_preview_models_start(s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void func_L00_00753158(vu0_q);

typedef struct { Label entries[3]; } Labels;

/* Populate both option lists, disable unavailable entries and restore the selections. */
void mp_two_list_screen_populate(Screen *p) {
    MultiplayerScreen *menu = &p->menu;
    u32 i;

    mp_menu_play_sound(7);
    p->pending = 0;
    mp_screen_push_layer((u8 *)menu);
    mp_screen_open_frame(menu, 0x14, 0xFFFFFFFF);
    gui_element_set_position_mp_menu(menu->element_id_base, 0.0f, 0.0f);
    {
        Labels labels, initial;
        libc_memset(&initial.entries[0], 0, sizeof(Label));
        initial.entries[0].id = 0x1B;
        initial.entries[0].text = text_get(0x3443);
        libc_memset(&initial.entries[1], 0, sizeof(Label));
        initial.entries[1].id = 0x15;
        initial.entries[1].text = text_get(0x177);
        libc_memset(&initial.entries[2], 0, sizeof(Label));
        initial.entries[2].id = 0x16;
        initial.entries[2].text = text_get(0x32CC);
        labels = initial;
        for (i = 0; i < 3; i++)
            gui_element_set_text_level(menu->element_id_base | labels.entries[i].id, (u32)labels.entries[i].text);
        {
            const char *opts[10] = {
                mp_get_team_name_text(0), mp_get_team_name_text(1), mp_get_team_name_text(2),
                mp_get_team_name_text(3), mp_get_team_name_text(4), mp_get_team_name_text(5),
                mp_get_team_name_text(6), mp_get_team_name_text(7), mp_get_team_name_text(8),
                mp_get_team_name_text(9)
            };
            mp_screen_start_widgets(menu);
            ((ListMethods *)menu->widgets[0]->vtable)->setItems(menu->widgets[0], p->count > 10 ? 10 : p->count, opts);
            {
                s32 state = p->enabled[0] ? 4 : 3;
                ((ListMethods *)menu->widgets[0]->vtable)->setState(menu->widgets[0], state, 0);
            }
            mp_preview_model_value = 0;
            if ((*(s32 **)((u8 *)p + 0x260))) {
                mp_preview_model_value = *(*(s32 **)((u8 *)p + 0x260));
                ((ListMethods *)(*(Widget **)((u8 *)menu + 0xB0))->vtable)->setValue((*(Widget **)((u8 *)menu + 0xB0)), *(*(s32 **)((u8 *)p + 0x260)));
            }
            {
                s32 state = p->enabled[1] ? 4 : 3;
                ((ListMethods *)menu->widgets[1]->vtable)->setState(menu->widgets[1], state, 0);
            }
            ((ListMethods *)menu->widgets[1]->vtable)->setItems(menu->widgets[1], mp_skin_count(), mp_skin_names_get());
            if (!p->enabled[2]) ((ListMethods *)menu->widgets[1]->vtable)->disable(menu->widgets[1], 7);
            if (!p->enabled[4]) ((ListMethods *)menu->widgets[1]->vtable)->disable(menu->widgets[1], 19);
            if (!p->enabled[3]) ((ListMethods *)menu->widgets[1]->vtable)->disable(menu->widgets[1], 18);
            if (!p->enabled[6]) ((ListMethods *)menu->widgets[1]->vtable)->disable(menu->widgets[1], 20);
            if (!p->enabled[5]) ((ListMethods *)menu->widgets[1]->vtable)->disable(menu->widgets[1], 21);
            mp_preview_skin = 0;
            if ((*(s32 **)((u8 *)p + 0x264))) {
                ((ListMethods *)menu->widgets[1]->vtable)->setValue(menu->widgets[1], *(*(s32 **)((u8 *)p + 0x264)));
                mp_preview_skin = *(*(s32 **)((u8 *)p + 0x264));
            }
        }
    }
    if (p->enabled[0]) mp_screen_set_selection(menu, 0, 0);
    else if (p->enabled[1]) mp_screen_set_selection(menu, 1, 0);
    else mp_screen_set_selection(menu, -1, 0);
    mp_screen_set_image(menu, 0x48, 3, 0x11, 0xFFFFFFFF);
    mp_preview_models_start(mp_preview_skin, mp_preview_model_value, 150, 362, 80, 260, 0.05f, -0.715f, -3.5f);
    func_L00_00753158(*D_L00_00221710);
}
